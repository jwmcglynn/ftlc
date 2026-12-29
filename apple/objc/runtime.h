// MIT License, see LICENSE

#pragma once
#include <objc/objc.h>

#include "../ftlc_import.h"

#define FTLC_OBJC(name) FTLC_IMPORT("/usr/lib/libobjc.A.dylib", name)
FTLC_OBJC("sel_registerName") SEL sel_registerName(const char*);
FTLC_OBJC("sel_getName") const char* sel_getName(SEL);
FTLC_OBJC("objc_lookUpClass") Class objc_lookUpClass(const char*);
FTLC_OBJC("objc_getClass") Class objc_getClass(const char*);
FTLC_OBJC("objc_getProtocol") struct objc_protocol* objc_getProtocol(const char*);

#ifdef __cplusplus
// A program casts objc_msgSend to functions of many types, so it needs the address in the system's library.
inline void (*ftlc_objc_msgSend())(void) {
  static void (*const send)(void) = reinterpret_cast<void (*)(void)>(ftlc_system_dlsym((void*)-2, "objc_msgSend"));
  return send;
}
#define objc_msgSend (*ftlc_objc_msgSend())

// metal-cpp declares these two and leaves them to the linker.
namespace MTL { class Device; }
namespace NS { class Array; }
#define FTLC_METAL(name) FTLC_IMPORT("/System/Library/Frameworks/Metal.framework/Metal", name)
FTLC_METAL("MTLCreateSystemDefaultDevice") MTL::Device* MTLCreateSystemDefaultDevice();
FTLC_METAL("MTLCopyAllDevices") NS::Array* MTLCopyAllDevices();
#endif
