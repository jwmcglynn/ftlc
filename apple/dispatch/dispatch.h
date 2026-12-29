// MIT License, see LICENSE

#pragma once
#include "../ftlc_import.h"

typedef struct dispatch_queue_s* dispatch_queue_t;
typedef struct dispatch_data_s* dispatch_data_t;
typedef struct dispatch_semaphore_s* dispatch_semaphore_t;
typedef unsigned long long dispatch_time_t;

#define DISPATCH_TIME_NOW 0ull
#define DISPATCH_TIME_FOREVER (~0ull)

#define FTLC_SYSTEM(name) FTLC_IMPORT("/usr/lib/libSystem.B.dylib", name)
FTLC_SYSTEM("dispatch_semaphore_create") dispatch_semaphore_t dispatch_semaphore_create(long);
FTLC_SYSTEM("dispatch_semaphore_wait") long dispatch_semaphore_wait(dispatch_semaphore_t, dispatch_time_t);
FTLC_SYSTEM("dispatch_semaphore_signal") long dispatch_semaphore_signal(dispatch_semaphore_t);
FTLC_SYSTEM("dispatch_time") dispatch_time_t dispatch_time(dispatch_time_t, long long);
FTLC_SYSTEM("dispatch_release") void ftlc_dispatch_release(void*);
FTLC_SYSTEM("dispatch_retain") void ftlc_dispatch_retain(void*);

// They take any dispatch object, and C++ converts none of them to void*.
#define dispatch_release(object) ftlc_dispatch_release((void*)(object))
#define dispatch_retain(object) ftlc_dispatch_retain((void*)(object))
