# Bazel

`ftlc.bzl` builds existing `cc_test` and `cc_binary` targets with FTLC, next to the regular C++ toolchain:

```python
load("@ftlc//bazel:ftlc.bzl", "ftlc_test")

ftlc_test(
    name = "foo_tests_ftlc",
    binary = ":foo_tests",
)
```

- Each source file is one `ftlc -c` action, shared by all programs that use it. Each program is one link action.
  FTLC generates code in the link, so the link is the expensive part and declares every header as an input.
- Objects are compiled with `-ffile-compilation-dir=.` and hold no absolute paths, so sandboxes, remote execution and a
  shared cache can be used.
- Copy the compiler to `bazel/bin/ftlc`, or name another one with `--@ftlc//bazel:compiler=//some:ftlc`.
- `--@ftlc//bazel:system_headers=//some:cc_library` adds system headers that FTLC does not bring.
- `-c opt` builds with `-O3`, every other mode with `-O0`.
- `data`, `env` and the dependencies of the target are used. `args` are not: set them on the `ftlc_test`.
- Prebuilt objects and libraries are errors, since FTLC links only what it compiled.
