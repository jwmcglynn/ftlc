// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once
#include "support/common.h"

// Objects made with -fembed-headers carry the text of their headers. A link reads those here and not from the disk, so
// it needs no files but the objects.
namespace Ftl::Carried {

struct File {
    String text;
    u64 hash = 0;
    String id;
    bool text_known = false;  // else the compile only saw that the file exists, as in __has_include
};

inline UnorderedMap<String, File> files;
inline bool only = false;                // every object of the link carries its headers: nothing else is looked up
inline Vec<String>* existing = nullptr;  // the compile notes the files it finds here

// Without ".", ".." and double slashes: one name for each file
inline String normal(StringView path) {
    Vec<StringView> parts;
    for (usize a = 0, b; a < path.size(); a = b + 1) {
        b = min(path.find('/', a), path.size());
        StringView p = path.substr(a, b - a);
        if (p.empty() || p == ".") continue;
        if (p == ".." && !parts.empty() && parts.back() != "..") parts.pop_back();
        else if (p != ".." || !path.starts_with('/')) parts.push_back(p);
    }
    String r = path.starts_with('/') ? "/" : "";
    for (StringView p : parts) {
        if (!r.empty() && r.back() != '/') r += '/';
        r += p;
    }
    return r.empty() ? "." : r;
}

inline const File* find(StringView path) {
    if (files.empty()) return nullptr;
    auto it = files.find(normal(path));
    return it == files.end() ? nullptr : &it->second;
}

// Bazel gives a header a second name in a _virtual_includes directory, which is a link to it. The disk would tell that
// they are one file, for #pragma once. Here the name, the text and that directory do.
inline void settle() {
    UnorderedSet<String> linked;
    auto key = [](const String& path, const File& f) {
        return "=" + std::to_string(f.hash) + path.substr(path.rfind('/') + 1);
    };
    for (const auto& [path, f] : files)
        if (f.text_known && path.contains("/_virtual_includes/")) linked.insert(key(path, f));
    for (auto& [path, f] : files) {
        String k = key(path, f);
        f.id = f.text_known && linked.contains(k) ? k : path;
    }
}

}
