// MIT License, see LICENSE

#pragma once
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>

typedef unsigned long ItemCount;
typedef struct OpaquePasteboardRef* PasteboardRef;
typedef void* PasteboardItemID;
typedef UInt32 PasteboardFlavorFlags;
typedef UInt32 PasteboardSyncFlags;

#define kPasteboardClipboard CFSTR("com.apple.pasteboard.clipboard")

#define FTLC_HISERVICES(name) FTLC_IMPORT("/System/Library/Frameworks/ApplicationServices.framework/Frameworks/HIServices.framework/HIServices", name)
FTLC_HISERVICES("PasteboardCreate") OSStatus PasteboardCreate(CFStringRef, PasteboardRef*);
FTLC_HISERVICES("PasteboardClear") OSStatus PasteboardClear(PasteboardRef);
FTLC_HISERVICES("PasteboardSynchronize") PasteboardSyncFlags PasteboardSynchronize(PasteboardRef);
FTLC_HISERVICES("PasteboardGetItemCount") OSStatus PasteboardGetItemCount(PasteboardRef, ItemCount*);
FTLC_HISERVICES("PasteboardGetItemIdentifier") OSStatus PasteboardGetItemIdentifier(PasteboardRef, unsigned long, PasteboardItemID*);
FTLC_HISERVICES("PasteboardCopyItemFlavors") OSStatus PasteboardCopyItemFlavors(PasteboardRef, PasteboardItemID, CFArrayRef*);
FTLC_HISERVICES("PasteboardCopyItemFlavorData") OSStatus PasteboardCopyItemFlavorData(PasteboardRef, PasteboardItemID, CFStringRef, CFDataRef*);
FTLC_HISERVICES("PasteboardPutItemFlavor") OSStatus PasteboardPutItemFlavor(PasteboardRef, PasteboardItemID, CFStringRef, CFDataRef, PasteboardFlavorFlags);
