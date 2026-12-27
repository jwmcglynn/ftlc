"""Builds existing cc_test and cc_binary targets with FTLC.

    load("@ftlc//bazel:ftlc.bzl", "ftlc_test")
    ftlc_test(name = "foo_tests_ftlc", binary = ":foo_tests")

An aspect walks the C++ dependencies of `binary` and compiles every source file with `ftlc -c`. The link is where FTLC
generates code, and it reads the headers again, so the link action declares them as inputs. Nothing is built with the
regular C++ toolchain.
"""

load("@rules_cc//cc/common:cc_common.bzl", "cc_common")
load("@rules_cc//cc/common:cc_info.bzl", "CcInfo")

_C = ["c", "S", "s"]
_CXX = ["cc", "cpp", "cxx", "c++", "C"]
# Prebuilt files, and languages that FTLC does not compile
_UNSUPPORTED = ["o", "a", "so", "lo", "dylib", "m", "mm", "cu", "cl"]

# Flags about warnings and Clang's driver, which change nothing here
_DROPPED = ("-W", "-Q", "-pedantic", "--pedantic")

def _used(flag):
    return flag.startswith("-Wp,") or not flag.startswith(_DROPPED)

FtlcInfo = provider(
    doc = "FTLC objects of a target and its dependencies.",
    fields = {
        "objects": "depset of the files to name in the link: object files, and a thin archive for each library",
        "members": "depset of the object files in the archives",
        "headers": "depset of every file the objects were compiled with, needed again by the link",
        "runfiles": "runfiles of the data attributes",
        "unsupported": "depset of labels with files that FTLC can neither compile nor link",
    },
)

def _targets(value):
    if type(value) == "Target":
        return [value]
    if type(value) == "list":
        return [v for v in value if type(v) == "Target"]
    return []

def _tokens(text):
    """Splits a flag as a Bourne shell does, which cc_library also does with its attributes."""
    out, word, started, quote, escaped = [], "", False, "", False
    for c in text.elems():
        if escaped:
            # in double quotes a backslash only escapes these two
            word += c if not quote or c in "\"\\" else "\\" + c
            escaped = False
        elif c == "\\" and quote != "'":
            escaped, started = True, True
        elif quote:
            if c == quote:
                quote = ""
            else:
                word += c
        elif c in "'\"":
            quote, started = c, True
        elif c in " \t":
            if started:
                out.append(word)
            word, started = "", False
        else:
            word += c
            started = True
    if quote or escaped:
        fail("unterminated quote or backslash in the flag: " + text)
    return out + [word] if started else out

def _substitute(ctx, text, targets):
    if "$(" not in text:
        return text
    text = ctx.expand_location(text, targets)
    for name, value in ctx.var.items():
        text = text.replace("$(" + name + ")", value)
    return text

def _expand(ctx, flags, targets, split = True):
    """Expands and splits flags. A flag that is one variable is split in any case, as in cc_library."""
    out = []
    for flag in flags:
        # "$$" is a "$" that starts no variable
        variable = flag.startswith("$(") and flag.endswith(")")
        flag = "$".join([_substitute(ctx, part, targets) for part in flag.split("$$")])
        out += _tokens(flag) if split or variable else [flag]
    return out

def _escaped(flag):
    # FTLC, like GCC, takes a backslash in a parameter file as an escape even in single quotes.
    return flag.replace("\\", "\\\\")

def _flag_file(ctx):
    args = ctx.actions.args()
    args.use_param_file("@%s", use_always = True)
    args.set_param_file_format("shell")
    return args

def _aspect_impl(target, ctx):
    attr = ctx.rule.attr
    deps = [
        d
        for name in _DEP_ATTRS
        for d in _targets(getattr(attr, name, None))
        if FtlcInfo in d
    ]
    transitive = [d[FtlcInfo] for d in deps]
    data = _targets(getattr(attr, "data", None))
    runfiles = ctx.runfiles(transitive_files = depset(transitive = [d[DefaultInfo].files for d in data])).merge_all(
        [d[DefaultInfo].default_runfiles for d in data] + [t.runfiles for t in transitive],
    )
    objects, members, headers, unsupported = [], [], [], []
    if hasattr(attr, "srcs") and (CcInfo in target or ctx.rule.kind in ["cc_binary", "cc_test"]):
        objects, headers, unsupported = _compile(target, ctx, deps)
        if objects and ctx.rule.kind == "cc_library" and not getattr(attr, "alwayslink", False):
            members = objects
            objects = [_archive(ctx, target.label.name, members)]
    elif CcInfo in target:
        # another rule that provides C++: its headers are used, a library it brings cannot be
        headers = [target[CcInfo].compilation_context.headers]
        if [1 for i in target[CcInfo].linking_context.linker_inputs.to_list() if i.owner == target.label and i.libraries]:
            unsupported = [str(target.label)]
    return [FtlcInfo(
        objects = depset(objects, transitive = [t.objects for t in transitive], order = "topological"),
        members = depset(members, transitive = [t.members for t in transitive]),
        headers = depset(transitive = headers + [t.headers for t in transitive]),
        runfiles = runfiles,
        unsupported = depset(unsupported, transitive = [t.unsupported for t in transitive]),
    )]

def _archive(ctx, name, members):
    """Writes a thin archive, which only names its members. The link leaves out members that nothing needs."""
    archive = ctx.actions.declare_file("_ftlc/{}/{}.a".format(name, name.split("/")[-1]))
    prefix = archive.dirname + "/"

    def field(text, width):
        return text + " " * (width - len(text))

    names, headers = "", ""
    for member in members:
        headers += field("/" + str(len(names)), 16) + field("0", 12) + field("0", 6) + field("0", 6) + field("644", 8) + field("0", 10) + "`\n"
        names += member.path.removeprefix(prefix) + "/\n"
    names += "\n" * (len(names) % 2)
    ctx.actions.write(archive, "!<thin>\n" + field("//", 48) + field(str(len(names)), 10) + "`\n" + names + headers)
    return archive

def _compile(target, ctx, deps):
    attr = ctx.rule.attr
    files = ctx.rule.files
    sources = [f for f in files.srcs if f.extension in _C + _CXX]
    unsupported = [str(target.label)] if [f for f in files.srcs if f.extension in _UNSUPPORTED] else []
    own = [target] if CcInfo in target else []
    context = cc_common.merge_compilation_contexts(
        compilation_contexts = [t[CcInfo].compilation_context for t in own + deps + [ctx.attr._system_headers] if CcInfo in t],
    )
    extra = [
        f
        for name in ["srcs", "hdrs", "textual_hdrs", "additional_compiler_inputs"]
        for f in getattr(files, name, [])
        if f not in sources
    ]
    inputs = depset(extra + sources, transitive = [context.headers])
    if not sources:
        return [], [inputs], unsupported

    location_targets = _targets(attr.srcs) + _targets(getattr(attr, "data", None)) + \
                       _targets(getattr(attr, "additional_compiler_inputs", None)) + _targets(getattr(attr, "deps", None))
    opt = ctx.var["COMPILATION_MODE"] == "opt"
    common = _flag_file(ctx)
    common.add_all(["-w", "-ffile-compilation-dir=."])
    if opt:
        common.add("-DNDEBUG")
    # as rules_cc does for users of the runfiles library
    common.add(target.label.repo_name, format = '-DBAZEL_CURRENT_REPOSITORY="%s"')
    root = target.label.workspace_root
    package = "/".join([p for p in [root, target.label.package] if p])
    quote = [root or ".", ctx.bin_dir.path + ("/" + root if root else "")]
    common.add_all(depset(quote, transitive = [context.quote_includes]), before_each = "-iquote")
    common.add_all(context.includes, before_each = "-I")
    if not own:
        for i in _expand(ctx, getattr(attr, "includes", []), [], split = False):
            path = package if i == "." else package + "/" + i
            common.add_all([path, ctx.bin_dir.path + "/" + path], before_each = "-isystem")
    common.add_all(context.system_includes, before_each = "-isystem")
    common.add_all(context.external_includes, before_each = "-isystem")
    common.add_all(context.defines, format_each = "-D%s", map_each = _escaped)
    defines = _expand(ctx, getattr(attr, "local_defines", []) + ([] if own else getattr(attr, "defines", [])), location_targets)
    common.add_all(defines, format_each = "-D%s", map_each = _escaped)

    cpp = ctx.fragments.cpp
    split = "no_copts_tokenization" not in ctx.features + getattr(attr, "features", [])
    copts = _expand(ctx, getattr(attr, "copts", []), location_targets, split = split)
    c_flags = cpp.copts + cpp.conlyopts + copts + _expand(ctx, getattr(attr, "conlyopts", []), location_targets, split = split)
    cxx_flags = cpp.copts + cpp.cxxopts + copts + _expand(ctx, getattr(attr, "cxxopts", []), location_targets, split = split)
    objects = []
    for source in sources:
        # a path that keeps sources of the same name apart
        stem = source.short_path.replace("../", "external/")
        obj = ctx.actions.declare_file("_ftlc/{}/{}.o".format(target.label.name, stem))
        args = _flag_file(ctx)
        args.add_all([f for f in (cxx_flags if source.extension in _CXX else c_flags) if _used(f)], map_each = _escaped)
        # The link optimizes at the highest level of any object, so a level chosen for one target must not stay.
        args.add("-O3" if opt else "-O0")
        args.add("-c", source)
        args.add("-o", obj)
        ctx.actions.run(
            executable = ctx.executable._ftlc,
            arguments = [common, args],
            inputs = inputs,
            outputs = [obj],
            env = {"FTLC_NOCACHE": "1", "FTLC_JOBS": "1"},
            mnemonic = "FtlcCompile",
            progress_message = "FTLC compiling " + source.short_path,
        )
        objects.append(obj)
    return objects, [inputs], unsupported

# `dep` and `actual`: rules that wrap a test, for example to change its configuration
_DEP_ATTRS = ["deps", "implementation_deps", "interface_deps", "dep", "actual"]

_COMPILER = {
    "_ftlc": attr.label(
        default = Label("//bazel:compiler"),
        executable = True,
        allow_single_file = True,
        cfg = "exec",
    ),
}
_HEADERS = {"_system_headers": attr.label(default = Label("//bazel:system_headers"), providers = [CcInfo])}

ftlc_aspect = aspect(
    implementation = _aspect_impl,
    attr_aspects = _DEP_ATTRS,
    fragments = ["cpp"],
    attrs = _COMPILER | _HEADERS,
)

_LINK_JOBS = 2

def _link_resources(_os, _inputs):
    return {"cpu": _LINK_JOBS, "memory": 4000}

def _link_impl(ctx):
    binary = ctx.attr.binary
    info = binary[FtlcInfo]
    unsupported = info.unsupported.to_list()
    if unsupported:
        fail("FTLC links only what it compiled, but {} needs files of {} that are prebuilt or in another language".format(
            binary.label,
            ", ".join(unsupported),
        ))
    out = ctx.actions.declare_file(ctx.label.name)
    args = _flag_file(ctx)
    args.add_all(["-w", "-j", str(_LINK_JOBS)])
    args.add_all(ctx.attr.linkopts, map_each = _escaped)
    args.add_all(info.objects)
    args.add("-o", out)
    ctx.actions.run(
        executable = ctx.executable._ftlc,
        arguments = [args],
        inputs = depset(transitive = [info.objects, info.members, info.headers]),
        outputs = [out],
        env = {"FTLC_NOCACHE": "1"},
        mnemonic = "FtlcLink",
        progress_message = "FTLC linking %{output}",
        resource_set = _link_resources,
    )
    providers = [OutputGroupInfo(objects = depset(transitive = [info.objects, info.members])), DefaultInfo(executable = out, files = depset([out]), runfiles = info.runfiles)]
    if RunEnvironmentInfo in binary:
        providers.append(binary[RunEnvironmentInfo])
    return providers

_ATTRS = dict(
    _COMPILER,
    binary = attr.label(
        doc = "The cc_test or cc_binary to build, or a rule that wraps one in its `dep` attribute.",
        mandatory = True,
        aspects = [ftlc_aspect],
    ),
    linkopts = attr.string_list(doc = "Flags for the FTLC link, such as -fdlopen."),
)

ftlc_binary = rule(implementation = _link_impl, attrs = _ATTRS, executable = True)
ftlc_test = rule(implementation = _link_impl, attrs = _ATTRS, test = True)
