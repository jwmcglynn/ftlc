#pragma once
namespace w {
namespace {
inline int in_header() { return 1; }
namespace deep {
inline int d() { return 7; }
}
}
inline int header_user() { return in_header(); }
}
