# Bazel

This package has C++ toolchains for x86-64 and arm64 Linux and for arm64 macOS. With them, `cc_library`, `cc_binary` and
`cc_test` targets build with FTLC as they are:

```python
# MODULE.bazel; with git_override or archive_override
bazel_dep(name = "ftlc", dev_dependency = True)
```

```
# .bazelrc
build:ftlc --@ftlc//bazel:enabled
build:ftlc --extra_toolchains=@ftlc//bazel:all
```

`bazel test --config=ftlc //...` then runs every test with FTLC. The flag does not reach the exec configuration, so
tools that run during the build keep the regular compiler.

- Each source file is one `ftlc -c` action, and each program one link action. FTLC generates code in the link, so that is
  the expensive part. Objects carry the headers that they were compiled with, and name the files of the workspace with
  relative paths: a link needs only its objects, and sandboxes, remote execution and a shared cache work.
- A `cc_library` without `alwayslink` is linked like a static library: source files that define nothing the program needs
  are left out, and so are their static initializers.
- FTLC compiles C and C++. Build Objective-C as a shared library with the regular compiler, and give FTLC the library
  and a C header. `//bazel:is_enabled` tells the two builds apart in a `select()`.
- `../apple` declares the parts of the macOS frameworks that C and C++ programs use. FTLC reads no Apple SDK.
- On Linux, headers that FTLC does not have itself, such as those of X11 and OpenGL, come from `/usr/include`. Programs
  cannot link the system's shared libraries there. Bazel does not track these headers, nor the system's libraries that a
  link on macOS looks at: machines that share a cache must have the same ones.
- Bazel builds the compiler from the source in this repository, first with the regular compiler and then with itself.
  On Linux the regular compiler has to be GCC 14, Clang 20 or later.
  That takes a minute and is cached. `--@ftlc//bazel:compiler=//some:ftlc` names another one.
- `-c opt` builds with `-O3 -DNDEBUG`, every other mode with `-O0`. FTLC's own warnings are off.
