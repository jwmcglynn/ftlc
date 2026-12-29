"""The configuration of the C++ toolchain in this package: which command line Bazel gives to FTLC."""

load("@rules_cc//cc:action_names.bzl", "ACTION_NAMES")
load(
    "@rules_cc//cc:cc_toolchain_config_lib.bzl",
    "action_config",
    "artifact_name_pattern",
    "env_entry",
    "env_set",
    "feature",
    "flag_group",
    "flag_set",
    "tool",
    "variable_with_value",
    "with_feature_set",
)
load("@rules_cc//cc/common:cc_common.bzl", "cc_common")
load("@rules_cc//cc/toolchains:cc_toolchain_config_info.bzl", "CcToolchainConfigInfo")

_COMPILE = [
    ACTION_NAMES.c_compile,
    ACTION_NAMES.cpp_compile,
    ACTION_NAMES.assemble,
    ACTION_NAMES.preprocess_assemble,
    ACTION_NAMES.linkstamp_compile,
]
_CXX = [ACTION_NAMES.cpp_compile, ACTION_NAMES.linkstamp_compile]

# FTLC writes no shared libraries, and its error message says so. Without these the analysis would fail for every
# library, needed or not.
_LINK = [
    ACTION_NAMES.cpp_link_executable,
    ACTION_NAMES.cpp_link_dynamic_library,
    ACTION_NAMES.cpp_link_nodeps_dynamic_library,
]
_ARCHIVE = ACTION_NAMES.cpp_link_static_library

def _apple_headers():
    root = Label("//apple").workspace_root
    return (root + "/" if root else "") + "apple"

def _flags(name, actions, flags, expand_if = None, iterate = None, enabled = True):
    return feature(
        name = name,
        enabled = enabled,
        flag_sets = [flag_set(
            actions = actions,
            flag_groups = [flag_group(flags = flags, expand_if_available = expand_if, iterate_over = iterate)],
        )],
    )

def _library(kind, groups):
    return flag_group(
        expand_if_equal = variable_with_value(name = "libraries_to_link.type", value = kind),
        flag_groups = groups,
    )

def _config_impl(ctx):
    macos = ctx.attr.os == "macos"
    compiler = tool(tool = ctx.file.compiler)
    actions = [action_config(action_name = a, enabled = True, tools = [compiler]) for a in _COMPILE + _LINK]
    actions.append(action_config(action_name = _ARCHIVE, enabled = True, tools = [compiler]))

    per_file = [ACTION_NAMES.c_compile, ACTION_NAMES.cpp_compile, ACTION_NAMES.preprocess_assemble, ACTION_NAMES.linkstamp_compile]
    features = [
        feature(name = "no_legacy_features"),
        feature(name = "opt"),
        feature(name = "dbg"),
        feature(name = "fastbuild"),
        # Objects go to the link by themselves, so nothing is archived for it.
        feature(name = "supports_start_end_lib", enabled = True),
        # An executable has no symbols, except with -g.
        feature(name = "no_stripping", enabled = True),
        # Bazel runs many of these at once. The link is where FTLC does most of its work.
        feature(
            name = "environment",
            enabled = True,
            env_sets = [
                env_set(actions = _COMPILE, env_entries = [env_entry("FTLC_NOCACHE", "1"), env_entry("FTLC_JOBS", "1")]),
                env_set(actions = _LINK, env_entries = [env_entry("FTLC_NOCACHE", "1"), env_entry("FTLC_JOBS", str(ctx.attr.link_jobs))]),
            ],
        ),
        feature(
            name = "default_compile_flags",
            enabled = True,
            flag_sets = [
                flag_set(
                    actions = _COMPILE,
                    # Objects that hold no absolute path and need no other file: any machine can link them.
                    flag_groups = [flag_group(flags = ["-ffile-compilation-dir=.", "-fembed-headers"])],
                ),
                flag_set(
                    actions = _COMPILE,
                    flag_groups = [flag_group(flags = ["-DNDEBUG"])],
                    with_features = [with_feature_set(features = ["opt"])],
                ),
            ],
        ),
        feature(
            name = "dependency_file",
            enabled = True,
            flag_sets = [flag_set(
                actions = per_file,
                flag_groups = [flag_group(flags = ["-MD", "-MF", "%{dependency_file}"], expand_if_available = "dependency_file")],
            )],
        ),
        _flags("preprocessor_defines", per_file, ["-D%{preprocessor_defines}"], iterate = "preprocessor_defines"),
        _flags("includes", per_file, ["-include", "%{includes}"], expand_if = "includes", iterate = "includes"),
        feature(
            name = "include_paths",
            enabled = True,
            flag_sets = [flag_set(
                actions = per_file,
                flag_groups = [
                    flag_group(flags = ["-iquote", "%{quote_include_paths}"], iterate_over = "quote_include_paths"),
                    flag_group(flags = ["-I%{include_paths}"], iterate_over = "include_paths"),
                    flag_group(flags = ["-isystem", "%{system_include_paths}"], iterate_over = "system_include_paths"),
                    flag_group(
                        flags = ["-isystem", "%{external_include_paths}"],
                        iterate_over = "external_include_paths",
                        expand_if_available = "external_include_paths",
                    ),
                ],
            )],
        ),
        _flags("system_headers", per_file, ["-idirafter", _apple_headers() if macos else "/usr/include"]),
        _flags("user_compile_flags", _COMPILE, ["%{user_compile_flags}"], "user_compile_flags", "user_compile_flags"),
        # The link optimizes everything at the highest level of any object, so a level that one target chose must not
        # stay. FTLC's warnings are its own; projects set theirs for the compiler they are developed with.
        feature(
            name = "final_compile_flags",
            enabled = True,
            flag_sets = [
                flag_set(actions = _COMPILE, flag_groups = [flag_group(flags = ["-w"])]),
                flag_set(
                    actions = _COMPILE,
                    flag_groups = [flag_group(flags = ["-O3"])],
                    with_features = [with_feature_set(features = ["opt"])],
                ),
                flag_set(
                    actions = _COMPILE,
                    flag_groups = [flag_group(flags = ["-O0"])],
                    with_features = [with_feature_set(not_features = ["opt"])],
                ),
            ],
        ),
        _flags("compiler_input_flags", _COMPILE, ["-c", "%{source_file}"], "source_file"),
        feature(
            name = "compiler_output_flags",
            enabled = True,
            flag_sets = [flag_set(
                actions = _COMPILE,
                flag_groups = [
                    flag_group(flags = ["-S"], expand_if_available = "output_assembly_file"),
                    flag_group(flags = ["-E"], expand_if_available = "output_preprocess_file"),
                    flag_group(flags = ["-o", "%{output_file}"], expand_if_available = "output_file"),
                ],
            )],
        ),
        feature(
            name = "archiver_flags",
            enabled = True,
            flag_sets = [flag_set(
                actions = [_ARCHIVE],
                flag_groups = [
                    flag_group(flags = ["ar", "rcsD"]),
                    flag_group(flags = ["%{output_execpath}"], expand_if_available = "output_execpath"),
                    flag_group(
                        iterate_over = "libraries_to_link",
                        expand_if_available = "libraries_to_link",
                        flag_groups = [
                            _library("object_file", [flag_group(flags = ["%{libraries_to_link.name}"])]),
                            _library("object_file_group", [flag_group(
                                flags = ["%{libraries_to_link.object_files}"],
                                iterate_over = "libraries_to_link.object_files",
                            )]),
                        ],
                    ),
                ],
            )],
        ),
        _flags("output_execpath_flags", _LINK, ["-w", "-o", "%{output_execpath}"], "output_execpath"),
        feature(
            name = "shared_flag",
            enabled = True,
            flag_sets = [flag_set(actions = _LINK[1:], flag_groups = [flag_group(flags = ["-shared"])])],
        ),
        _flags("library_search_directories", _LINK, ["-L%{library_search_directories}"], "library_search_directories", "library_search_directories"),
        _flags(
            "runtime_library_search_directories",
            _LINK,
            ["-Wl,-rpath," + ("@loader_path" if macos else "$ORIGIN") + "/%{runtime_library_search_directories}"],
            "runtime_library_search_directories",
            "runtime_library_search_directories",
        ),
        feature(
            name = "libraries_to_link",
            enabled = True,
            flag_sets = [flag_set(
                actions = _LINK,
                flag_groups = [flag_group(
                    iterate_over = "libraries_to_link",
                    expand_if_available = "libraries_to_link",
                    flag_groups = [
                        _library("object_file_group", [
                            flag_group(flags = ["-Wl,--start-lib"], expand_if_false = "libraries_to_link.is_whole_archive"),
                            flag_group(
                                flags = ["%{libraries_to_link.object_files}"],
                                iterate_over = "libraries_to_link.object_files",
                            ),
                            flag_group(flags = ["-Wl,--end-lib"], expand_if_false = "libraries_to_link.is_whole_archive"),
                        ]),
                        _library("object_file", [flag_group(flags = ["%{libraries_to_link.name}"])]),
                        _library("interface_library", [flag_group(flags = ["%{libraries_to_link.name}"])]),
                        _library("static_library", [flag_group(flags = ["%{libraries_to_link.name}"])]),
                        _library("dynamic_library", [flag_group(flags = ["-l%{libraries_to_link.name}"])]),
                        _library("versioned_dynamic_library", [flag_group(flags = ["-l:%{libraries_to_link.name}"])]),
                    ],
                )],
            )],
        ),
        _flags("user_link_flags", _LINK, ["%{user_link_flags}"], "user_link_flags", "user_link_flags"),
        _flags("linker_param_file", _LINK + [_ARCHIVE], ["@%{linker_param_file}"], "linker_param_file"),
    ]
    return cc_common.create_cc_toolchain_config_info(
        ctx = ctx,
        features = features,
        action_configs = actions,
        artifact_name_patterns = [
            artifact_name_pattern(category_name = "dynamic_library", prefix = "lib", extension = ".dylib"),
        ] if macos else [],
        cxx_builtin_include_directories = [_apple_headers()] if macos else ["/usr/include"],
        toolchain_identifier = "ftlc-" + ctx.attr.cpu,
        compiler = "ftlc",
        target_cpu = ctx.attr.cpu,
        target_system_name = ctx.attr.cpu,
        target_libc = ctx.attr.os,
        abi_version = "ftlc",
        abi_libc_version = "ftlc",
    )

ftlc_cc_toolchain_config = rule(
    implementation = _config_impl,
    attrs = {
        "compiler": attr.label(allow_single_file = True, mandatory = True, cfg = "exec"),
        "cpu": attr.string(mandatory = True),
        "os": attr.string(mandatory = True, values = ["linux", "macos"]),
        "link_jobs": attr.int(default = 2),
    },
    provides = [CcToolchainConfigInfo],
)
