// MIT License, see LICENSE

#pragma once
#include <mach/mach.h>

#include "../ftlc_import.h"

FTLC_IMPORT("/usr/lib/libSystem.B.dylib", "mach_port_deallocate") int ftlc_mach_port_deallocate(unsigned, unsigned);
#define mach_port_deallocate ftlc_mach_port_deallocate
