// MIT License, see LICENSE

#pragma once

// FTLC reads no Apple SDK. These headers declare the parts of the system frameworks that programs in C and C++ use, and
// name the library that each function is in.
#ifdef __cplusplus
#define FTLC_IMPORT(lib, name) extern "C" __attribute__((import_module(lib), import_name(name)))
#else
#define FTLC_IMPORT(lib, name) extern __attribute__((import_module(lib), import_name(name)))
#endif
FTLC_IMPORT("/usr/lib/libSystem.B.dylib", "dlsym") void* ftlc_system_dlsym(void*, const char*);

// A variable of a library that the program links
#define FTLC_SYSTEM_VAR(type, name) (*(type*)ftlc_system_dlsym((void*)-2, name))
