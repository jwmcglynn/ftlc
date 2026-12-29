// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// What the first compiler, built by GCC or Clang, needs from its host. FTLC's own library has all of it everywhere.
#pragma once

#if defined(__APPLE__) && !defined(__FTLC__)
#include <sys/mman.h>
#include <sys/stat.h>

#define st_mtim st_mtimespec
#define st_ctim st_ctimespec
#define MADV_HUGEPAGE MADV_NORMAL

struct cpu_set_t;
inline int sched_getaffinity(int, unsigned long, cpu_set_t*) { return -1; }
#endif
