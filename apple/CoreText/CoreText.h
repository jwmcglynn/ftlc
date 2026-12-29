// MIT License, see LICENSE

#pragma once
#include <CoreFoundation/CoreFoundation.h>

typedef const struct __CTFont* CTFontRef;
typedef const struct __CTFontDescriptor* CTFontDescriptorRef;
typedef uint32_t CTFontTableTag;
typedef uint32_t CTFontTableOptions;

#define kCTFontTableOptionNoOptions 0u
#define kCTFontTraitItalic (1u << 0)
#define kCTFontFamilyNameAttribute FTLC_SYSTEM_VAR(const CFStringRef, "kCTFontFamilyNameAttribute")
#define kCTFontTraitsAttribute FTLC_SYSTEM_VAR(const CFStringRef, "kCTFontTraitsAttribute")
#define kCTFontSymbolicTrait FTLC_SYSTEM_VAR(const CFStringRef, "kCTFontSymbolicTrait")
#define kCTFontWeightTrait FTLC_SYSTEM_VAR(const CFStringRef, "kCTFontWeightTrait")
#define kCTFontWidthTrait FTLC_SYSTEM_VAR(const CFStringRef, "kCTFontWidthTrait")

#define FTLC_CT(name) FTLC_IMPORT("/System/Library/Frameworks/CoreText.framework/CoreText", name)
FTLC_CT("CTFontCopyAvailableTables") CFArrayRef CTFontCopyAvailableTables(CTFontRef, CTFontTableOptions);
FTLC_CT("CTFontCopyTable") CFDataRef CTFontCopyTable(CTFontRef, CTFontTableTag, CTFontTableOptions);
FTLC_CT("CTFontCreateWithFontDescriptor") CTFontRef CTFontCreateWithFontDescriptor(CTFontDescriptorRef, CGFloat, const void*);
FTLC_CT("CTFontDescriptorCopyAttribute") CFTypeRef CTFontDescriptorCopyAttribute(CTFontDescriptorRef, CFStringRef);
FTLC_CT("CTFontDescriptorCreateMatchingFontDescriptors") CFArrayRef CTFontDescriptorCreateMatchingFontDescriptors(CTFontDescriptorRef, CFSetRef);
FTLC_CT("CTFontDescriptorCreateWithAttributes") CTFontDescriptorRef CTFontDescriptorCreateWithAttributes(CFDictionaryRef);
FTLC_CT("CTFontManagerCopyAvailableFontFamilyNames") CFArrayRef CTFontManagerCopyAvailableFontFamilyNames(void);
