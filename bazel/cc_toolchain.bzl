"""Declares the C++ toolchains of this package."""

load("@rules_cc//cc/toolchains:cc_toolchain.bzl", "cc_toolchain")
load(":cc_toolchain_config.bzl", "ftlc_cc_toolchain_config")

def _tool_files_impl(ctx):
    return [DefaultInfo(files = depset(ctx.files.srcs))]

# Files in the configuration of the tools that run during a build. cc_toolchain takes its linker_files in the
# configuration of the program instead, which would need a second compiler.
_tool_files = rule(
    implementation = _tool_files_impl,
    attrs = {"srcs": attr.label_list(allow_files = True, cfg = "exec")},
)

def ftlc_toolchain(name, os, cpu):
    """A toolchain for programs of `os` on `cpu`, used when --@ftlc//bazel:enabled is set.

    Args:
      name: The name of the toolchain() target.
      os: linux or macos.
      cpu: x86_64 or arm64.
    """
    ftlc_cc_toolchain_config(
        name = name + "_config",
        compiler = ":compiler",
        cpu = ("darwin_" if os == "macos" else "") + cpu,
        os = os,
    )
    _tool_files(
        name = name + "_compiler",
        srcs = [":compiler"],
    )
    _tool_files(
        name = name + "_files",
        srcs = [":compiler"] + (["//apple"] if os == "macos" else []),
    )
    native.filegroup(
        name = name + "_none",
        srcs = [],
    )
    cc_toolchain(
        name = name + "_cc",
        all_files = name + "_files",
        ar_files = name + "_compiler",
        as_files = name + "_files",
        compiler_files = name + "_files",
        dwp_files = name + "_none",
        linker_files = name + "_compiler",
        objcopy_files = name + "_none",
        strip_files = name + "_none",
        supports_header_parsing = False,
        toolchain_config = name + "_config",
    )
    platform = ["@platforms//os:" + os, "@platforms//cpu:" + cpu]
    native.toolchain(
        name = name,
        exec_compatible_with = platform,
        target_compatible_with = platform,
        target_settings = [":is_enabled"],
        toolchain = name + "_cc",
        toolchain_type = "@bazel_tools//tools/cpp:toolchain_type",
    )
