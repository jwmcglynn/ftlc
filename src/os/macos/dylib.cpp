// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#include "support/libraries.h"
#include "support/track.h"
#if defined(__APPLE__)
#include <dlfcn.h>
#include <mach-o/dyld.h>
#endif

namespace Ftl {

static u64 take_uleb(StringView s, usize& at) {
    u64 v = 0;
    for (u32 shift = 0; at < s.size(); shift += 7) {
        u8 b = u8(s[at++]);
        if (shift < 64) v |= u64(b & 127) << shift;
        if (!(b & 128)) break;
    }
    return v;
}
// The flags of an exported symbol; the export trie has one node for each point where names part.
static bool find_export(StringView trie, StringView name, u64& flags) {
    if (trie.empty()) return false;
    String symbol = "_" + String(name);
    StringView rest = symbol;
    for (usize at = 0, steps = 0; at < trie.size() && steps++ <= symbol.size();) {
        u64 leaf = take_uleb(trie, at);
        if (rest.empty()) return leaf != 0 && (flags = take_uleb(trie, at), true);
        at += leaf;
        if (at >= trie.size()) return false;
        u32 children = u8(trie[at++]);
        bool found = false;
        while (children-- && !found) {
            usize end = trie.find('\0', at);
            if (end == StringView::npos) return false;
            StringView edge = trie.substr(at, end - at);
            at = end + 1;
            u64 node = take_uleb(trie, at);
            if (!edge.empty() && rest.starts_with(edge)) rest.remove_prefix(edge.size()), at = node, found = true;
        }
        if (!found) return false;
    }
    return false;
}

LinkLibraries::LinkLibraries() {
    list.push_back({.name = "/usr/lib/libSystem.B.dylib"});
    linked_.push_back(nullptr);
}

bool LinkLibraries::read_commands(Image& i, StringView head, StringView file, const char* loaded) {
    u32 count = get_le<u32>(head, 16);
    u64 link_at = 0, link_from = 0, text = 0, export_off = 0, export_size = 0;
    auto text_at = [&](usize c, u32 size, u32 off) {
        StringView s = off < size ? head.substr(c + off, size - off) : StringView();
        return String(s.substr(0, s.find('\0')));
    };
    usize at = 32;
    for (u32 k = 0; k < count; ++k) {
        u32 cmd = get_le<u32>(head, at), size = get_le<u32>(head, at + 4);
        if (size < 8 || size > head.size() - at) return false;
        switch (cmd) {
            case 0x19:
                if (head.substr(at + 8, 7) == StringView("__TEXT\0", 7)) text = get_le<u64>(head, at + 24);
                if (head.substr(at + 8, 11) == StringView("__LINKEDIT\0", 11))
                    link_at = get_le<u64>(head, at + 24), link_from = get_le<u64>(head, at + 40);
                break;
            case 0xd:
                i.name = text_at(at, size, get_le<u32>(head, at + 8));
                i.current = get_le<u32>(head, at + 16), i.compatible = get_le<u32>(head, at + 20);
                break;
            case 0x8000001f: i.reexports.push_back(text_at(at, size, get_le<u32>(head, at + 8))); break;
            case 0x8000001c: i.rpaths.push_back(text_at(at, size, get_le<u32>(head, at + 8))); break;
            case 0x22:
            case 0x80000022: export_off = get_le<u32>(head, at + 40), export_size = get_le<u32>(head, at + 44); break;
            case 0x80000033: export_off = get_le<u32>(head, at + 8), export_size = get_le<u32>(head, at + 12); break;
        }
        at += size;
        if (at == head.size() && k + 1 < count) return false;
    }
    if (loaded) i.exports = StringView(loaded + (link_at - text) + (export_off - link_from), export_size);
    else if (export_off > file.size() || export_size > file.size() - export_off) return false;
    else i.exports = file.substr(export_off, export_size);
    return true;
}

LinkLibraries::Image* LinkLibraries::open_file(const String& path) {
    if (auto it = by_name_.find(path); it != by_name_.end()) return it->second;
    Image& i = *images_.emplace_back(std::make_unique<Image>());
    i.file = read_file(path.c_str()), i.dir = path.substr(0, path.rfind('/') + 1);
    StringView f = i.file;
    auto be = [&](usize at, u32 bytes) {
        u64 v = 0;
        for (u32 k = 0; k < bytes; ++k) v = v << 8 | (at + k < f.size() ? u8(f[at + k]) : 0);
        return v;
    };
    constexpr u32 arm64 = 0x0100000c;
    if (u64 magic = be(0, 4); magic == 0xcafebabe || magic == 0xcafebabf) {
        bool wide = magic & 1;
        StringView whole = f, slice;
        for (u64 k = 0, n = min<u64>(be(4, 4), 64); k < n; ++k) {
            usize at = 8 + k * (wide ? 32 : 20);
            if (be(at, 4) != arm64 || (be(at + 4, 4) & 0xff) == 2) continue;
            u64 off = be(at + 8, wide ? 8 : 4), size = be(at + (wide ? 16 : 12), wide ? 8 : 4);
            if (off < whole.size()) slice = whole.substr(off, size);
        }
        if (slice.empty()) fatal("'{}' has no code for arm64", path);
        f = slice;
    }
    if (get_le<u32>(f, 0) != 0xfeedfacf || f.size() < 32) fatal("'{}' is not a shared library", path);
    if (get_le<u32>(f, 4) != arm64 || (get_le<u32>(f, 8) & 0xff) == 2) fatal("'{}' has no code for arm64", path);
    if (u32 type = get_le<u32>(f, 12); type != 6 && type != 9) fatal("'{}' is not a shared library", path);
    if (!read_commands(i, f.substr(0, 32 + u64(get_le<u32>(f, 20))), f, nullptr)) fatal("'{}' is damaged", path);
    if (i.name.empty()) i.name = path;
    return by_name_[path] = &i;
}

#if defined(__APPLE__)
// Where dyld may have loaded a library from: without the version in the path of a framework or in the name of a file
static String plain_path(StringView p) {
    String r(p);
    if (usize v = r.find("/Versions/"); v != String::npos)
        if (usize e = r.find('/', v + 10); e != String::npos) r.erase(v, e - v);
    usize dot = r.find('.', r.rfind('/') + 1);
    return r.substr(0, dot);
}
#endif
// The system's libraries have no files: they are read as dyld loads them. Loading a library runs its code, so only those
// in dyld's shared cache are taken, whatever a .tbd file or another library names. The start of the path is not enough:
// dyld looks for a library that does not exist in /usr/local/lib.
LinkLibraries::Image* LinkLibraries::open_system(const String& path) {
    if (auto it = by_name_.find(path); it != by_name_.end()) return it->second;
    if ((!path.starts_with("/usr/lib/") && !path.starts_with("/System/Library/")) || path.find("/../") != String::npos)
        return by_name_[path] = nullptr;
    Image* r = nullptr;
#if defined(__APPLE__)
    // By name: the library of an older ftlc that builds this one does not declare it
    static auto in_shared_cache =
        reinterpret_cast<bool (*)(const char*)>(dlsym(RTLD_DEFAULT, "_dyld_shared_cache_contains_path"));
    static bool noted = false;
    if (!noted) noted = true, read_file("/System/Library/CoreServices/SystemVersion.plist");  // for the build cache
    if (in_shared_cache && in_shared_cache(path.c_str()) && dlopen(path.c_str(), RTLD_LAZY | RTLD_LOCAL)) {
        String want = plain_path(path);
        i64 at = -1;
        for (u32 k = 0, n = _dyld_image_count(); k < n; ++k) {
            const char* have = _dyld_get_image_name(k);
            if (!have) continue;
            if (path == have) {
                at = k;
                break;
            }
            if (at < 0 && plain_path(have) == want) at = k;
        }
        if (at >= 0) {
            const char* head = reinterpret_cast<const char*>(_dyld_get_image_header(u32(at)));
            Image& i = *images_.emplace_back(std::make_unique<Image>());
            if (!read_commands(i, StringView(head, 32 + usize(get_le<u32>(StringView(head, 32), 20))), {}, head) || i.name.empty())
                fatal("cannot read what '{}' exports", path);
            r = &i;
            by_name_.try_emplace(i.name, r);
        }
    }
#endif
    return by_name_[path] = r;
}

void LinkLibraries::add(Image* i, bool weak) {
    given = true;
    if (i->name == list[0].name) {
        whole_system_ = true;
        return;
    }
    for (LinkedLibrary& l : list)
        if (l.name == i->name) {
            l.weak &= weak;
            return;
        }
    list.push_back({i->name, i->current, i->compatible, weak});
    linked_.push_back(i);
}
void LinkLibraries::add_file(const String& path, bool weak) {
    if (path.ends_with(".tbd")) {
        String t = read_file(path.c_str());
        usize at = t.find("install-name:");
        if (at == String::npos) fatal("'{}' names no library", path);
        at = t.find_first_not_of(" '\"", at + 13);
        if (at == String::npos) fatal("'{}' is damaged", path);
        String name = t.substr(at, t.find_first_of(" '\"\n", at) - at);
        if (!add_system(name, weak)) fatal("'{}' stands for '{}', which this system does not have", path, name);
        return;
    }
    add(open_file(path), weak);
}
bool LinkLibraries::add_system(const String& path, bool weak) {
    Image* i = open_system(path);
    if (i) add(i, weak);
    return i;
}
void LinkLibraries::add_framework(const String& name, bool weak) {
    String file = "/" + name + ".framework/" + name;
    Vec<String> dirs = framework_dirs;
    dirs.push_back("/Library/Frameworks");
    for (const String& d : dirs) {
        for (const char* ext : {"", ".tbd"}) {
            struct stat st;
            Track::probe(d + file + ext);
            if (stat((d + file + ext).c_str(), &st) == 0 && S_ISREG(st.st_mode)) return add_file(d + file + ext, weak);
        }
    }
    if (add_system("/System/Library/Frameworks" + file, weak)) return;
#if defined(__APPLE__)
    fatal("-framework {}: there is no such framework", name);
#else
    fatal("-framework {}: only ftlc on macOS can read the system's libraries", name);
#endif
}

LinkLibraries::Image* LinkLibraries::reexported(const Image& from, const String& name) {
    auto file = [](const String& p) {
        struct stat st;
        return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
    };
    if (name[0] == '/') return file(name) ? open_file(name) : open_system(name);
    if (name.starts_with("@loader_path/"))
        if (String p = from.dir + name.substr(13); file(p)) return open_file(p);
    String base = name.starts_with("@rpath/") ? name.substr(7) : name.substr(name.rfind('/') + 1);
    Vec<String> dirs = from.rpaths;
    dirs.insert(dirs.end(), rpaths.begin(), rpaths.end()), dirs.push_back(from.dir + ".");
    for (String d : dirs) {
        if (d.starts_with("@loader_path")) d = from.dir + "." + d.substr(12);
        if (file(d + "/" + base)) return open_file(d + "/" + base);
    }
    return nullptr;
}
const LinkLibraries::Image* LinkLibraries::defining(const Image& in, StringView symbol, u64& flags, Vec<const Image*>& seen) {
    if (contains(seen, &in)) return nullptr;
    seen.push_back(&in);
    if (find_export(in.exports, symbol, flags)) return &in;
    for (const String& n : in.reexports)
        if (const Image* i = reexported(in, n))
            if (const Image* d = defining(*i, symbol, flags, seen)) return d;
    return nullptr;
}
// The parts of libSystem whose place FTLC's own C library takes: its files, threads and locales are other types.
static bool own_library(StringView name) {
    for (StringView part : {"c", "m", "malloc", "pthread", "info", "kernel", "platform"})
        if (name == "/usr/lib/system/libsystem_" + String(part) + ".dylib") return true;
    return false;
}
LinkLibraries::Symbol LinkLibraries::find(StringView name) {
    u64 flags = 0;
    for (usize k = 1; k <= linked_.size(); ++k) {
        bool system = k == linked_.size();  // libSystem comes last
        const Image* i = system ? open_system(list[0].name) : linked_[k];
        Vec<const Image*> seen;
        const Image* d = i ? defining(*i, name, flags, seen) : nullptr;
        if (!d || (system && !whole_system_ && own_library(d->name))) continue;
        return {u32(system ? 1 : k + 1), !system && list[k].weak, (flags & 3) == 1};
    }
    return {};
}
bool LinkLibraries::only_in_system(StringView name) {
    u64 flags = 0;
    Vec<const Image*> seen;
    const Image* i = open_system(list[0].name);
    return i && defining(*i, name, flags, seen);
}

}
