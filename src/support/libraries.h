// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once
#include "support/common.h"

namespace Ftl {

// A shared library that the program loads, as its load command names it
struct LinkedLibrary {
    String name;
    u32 current = 1 << 16, compatible = 1 << 16;
    bool weak = false;  // the program starts without it
};
struct ImportedSymbol {
    String name;
    u32 library = 0;  // from 1, in the order of the load commands
    bool weak = false;
};

// The shared libraries of a link, and what they export (os/macos/dylib.cpp)
class LinkLibraries {
   public:
    struct Symbol {
        u32 library = 0;  // 0: no library has it
        bool weak = false, per_thread = false;
    };
    Vec<LinkedLibrary> list;
    Vec<String> rpaths, framework_dirs;

    LinkLibraries();
    void add_file(const String& path, bool weak = false);
    bool add_system(const String& path, bool weak = false);
    void add_framework(const String& name, bool weak);
    Symbol find(StringView name);
    bool only_in_system(StringView name);

   private:
    struct Image {
        String file, name, dir;
        StringView exports;
        Vec<String> reexports, rpaths;
        u32 current = 1 << 16, compatible = 1 << 16;
    };
    Vec<Unique<Image>> images_;
    Vec<Image*> linked_;  // in step with list
    UnorderedMap<String, Image*> by_name_;

   public:
    bool given = false;  // the command names a library

   private:
    bool whole_system_ = false;

    void add(Image* i, bool weak);
    static bool read_commands(Image& i, StringView commands, StringView file, const char* loaded);
    Image* open_file(const String& path);
    Image* open_system(const String& path);
    Image* reexported(const Image& from, const String& name);
    const Image* defining(const Image& in, StringView symbol, u64& flags, Vec<const Image*>& seen);
};

// The function pointers of a program that links shared libraries are addresses that a library can call: the entry of
// function k is at native_functions + 8 * k (the table is made in os/macos/macho.cpp and mapped there by
// __ftl_native_init). A constant address lets function pointers stay constants, wherever a program stores them.
inline constexpr i64 native_functions = 0x5f0000000000, native_function_size = 8;

}
