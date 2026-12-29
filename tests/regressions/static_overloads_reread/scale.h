// Static overloads of a header that the second C++ file reads anew because it defines SCALE. A program with a C file
// kept the first file's later overloads next to the second file's, and gave the third file the second file's functions.
#pragma once
struct Point { float x, y; };
#if defined(SCALE)
#endif
namespace scaling {}
static inline float truncated(float f) { return (float)(int)f; }
static inline Point truncated(const Point& p) { return Point{(float)(int)p.x, (float)(int)p.y}; }
#ifdef SCALE
static inline int version(int) { return SCALE; }
static inline int version(const Point&) { return SCALE + 1; }
static const int kVersion = SCALE;
static int single() { return SCALE; }
#else
static inline int version(int) { return 0; }
static inline int version(const Point&) { return 1; }
static const int kVersion = 0;
static int single() { return 0; }
#endif
struct Last {};
