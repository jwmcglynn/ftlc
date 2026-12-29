// MIT License, see LICENSE

#pragma once
#include <stdint.h>

#include "../ftlc_import.h"

typedef long CFIndex;
typedef double CFTimeInterval;
typedef double CGFloat;
typedef unsigned char Boolean;
typedef unsigned char UInt8;
typedef uint32_t UInt32;
typedef int32_t SInt32;
typedef SInt32 OSStatus;
typedef unsigned CFStringEncoding;
typedef CFIndex CFNumberType;
typedef const void* CFTypeRef;
typedef const struct __CFAllocator* CFAllocatorRef;
typedef const struct __CFString* CFStringRef;
typedef const struct __CFArray* CFArrayRef;
typedef const struct __CFData* CFDataRef;
typedef const struct __CFDictionary* CFDictionaryRef;
typedef const struct __CFNumber* CFNumberRef;
typedef const struct __CFSet* CFSetRef;
typedef struct { CFIndex location, length; } CFRange;
typedef struct { CFIndex version; const void* functions[5]; } CFDictionaryKeyCallBacks;
typedef struct { CFIndex version; const void* functions[4]; } CFDictionaryValueCallBacks;
typedef struct { CFIndex version; const void* functions[5]; } CFSetCallBacks;

enum { noErr = 0 };
#define kCFAllocatorDefault ((CFAllocatorRef)0)
#define kCFStringEncodingUTF8 0x08000100u
#define kCFNumberDoubleType 13
#define kCFTypeDictionaryKeyCallBacks FTLC_SYSTEM_VAR(const CFDictionaryKeyCallBacks, "kCFTypeDictionaryKeyCallBacks")
#define kCFTypeDictionaryValueCallBacks FTLC_SYSTEM_VAR(const CFDictionaryValueCallBacks, "kCFTypeDictionaryValueCallBacks")
#define kCFTypeSetCallBacks FTLC_SYSTEM_VAR(const CFSetCallBacks, "kCFTypeSetCallBacks")

static inline CFRange CFRangeMake(CFIndex location, CFIndex length) {
  CFRange range = {location, length};
  return range;
}

#define FTLC_CF(name) FTLC_IMPORT("/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation", name)
FTLC_CF("CFRetain") CFTypeRef CFRetain(CFTypeRef);
FTLC_CF("CFRelease") void CFRelease(CFTypeRef);
FTLC_CF("CFStringGetLength") CFIndex CFStringGetLength(CFStringRef);
FTLC_CF("CFStringGetMaximumSizeForEncoding") CFIndex CFStringGetMaximumSizeForEncoding(CFIndex, CFStringEncoding);
FTLC_CF("CFStringGetCString") Boolean CFStringGetCString(CFStringRef, char*, CFIndex, CFStringEncoding);
FTLC_CF("CFStringCreateWithCString") CFStringRef CFStringCreateWithCString(CFAllocatorRef, const char*, CFStringEncoding);
FTLC_CF("CFDataCreate") CFDataRef CFDataCreate(CFAllocatorRef, const UInt8*, CFIndex);
FTLC_CF("CFDataGetLength") CFIndex CFDataGetLength(CFDataRef);
FTLC_CF("CFDataGetBytePtr") const UInt8* CFDataGetBytePtr(CFDataRef);
FTLC_CF("CFArrayGetCount") CFIndex CFArrayGetCount(CFArrayRef);
FTLC_CF("CFArrayGetValueAtIndex") const void* CFArrayGetValueAtIndex(CFArrayRef, CFIndex);
FTLC_CF("CFDictionaryGetValue") const void* CFDictionaryGetValue(CFDictionaryRef, const void*);
FTLC_CF("CFDictionaryCreate") CFDictionaryRef CFDictionaryCreate(CFAllocatorRef, const void**, const void**, CFIndex, const CFDictionaryKeyCallBacks*, const CFDictionaryValueCallBacks*);
FTLC_CF("CFNumberGetValue") Boolean CFNumberGetValue(CFNumberRef, CFNumberType, void*);
FTLC_CF("CFSetCreate") CFSetRef CFSetCreate(CFAllocatorRef, const void**, CFIndex, const CFSetCallBacks*);
FTLC_CF("__CFStringMakeConstantString") CFStringRef __CFStringMakeConstantString(const char*);
#define __builtin___CFStringMakeConstantString(text) __CFStringMakeConstantString(text)
#define CFSTR(text) __CFStringMakeConstantString("" text "")

// The import cannot pass a structure.
static inline void CFDataGetBytes(CFDataRef data, CFRange range, UInt8* buffer) {
  __builtin_memcpy(buffer, CFDataGetBytePtr(data) + range.location, (unsigned long)range.length);
}
