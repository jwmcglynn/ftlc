# Bazel

`ftlc.bzl` builds existing `cc_test` and `cc_binary` targets with FTLC, next to the regular C++ toolchain:

```python
load("@ftlc//bazel:ftlc.bzl", "ftlc_test")

ftlc_test(
    name = "foo_tests_ftlc",
    binary = ":foo_tests",
)
```

Make this repository known as `@ftlc`, for example with `local_path_override` or `git_override` and
`bazel_dep(name = "ftlc")`.

- Each source file is one `ftlc -c` action, shared by all programs that use it. Each program is one link action.
  FTLC generates code in the link, so the link is the expensive part and declares every header as an input.
- A `cc_library` without `alwayslink` is linked like a static library: source files that define nothing the program
  needs are left out, and so are their static initializers. Bazel links a `cc_test` with shared libraries by default,
  which keeps all of them: a library that only registers something in an initializer needs `alwayslink` here.
- Objects are compiled with `-ffile-compilation-dir=.` and hold no absolute paths, so sandboxes, remote execution and a
  shared cache can be used. A target must not add one itself, for example with `-ffile-prefix-map=/absolute=...`.
- Name the compiler with `--@ftlc//bazel:compiler=//some:ftlc`. The default is the file `bazel/bin/ftlc` of this
  repository, which is not part of it.
- `--@ftlc//bazel:system_headers=//some:cc_library` adds system headers that FTLC does not bring.
- `-c opt` builds with `-O3`, every other mode with `-O0`.
- `data`, `env` and the dependencies of the target are used. `args` are not: set them on the `ftlc_test`.
- `linkopts` of the targets are ignored: FTLC links no libraries. Flags for the FTLC link go into `linkopts` of the
  `ftlc_test`.
- Prebuilt objects and libraries are errors, since FTLC links only what it compiled. So are Objective-C sources.
