// MIT License, see LICENSE

#pragma once
#ifndef __cplusplus
#include <stdbool.h>
#endif

typedef struct objc_selector* SEL;
typedef struct objc_class* Class;
struct objc_object { Class isa; };
typedef struct objc_object* id;
typedef bool BOOL;
#define YES ((BOOL)1)
#define NO ((BOOL)0)
