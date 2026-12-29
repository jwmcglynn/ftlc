#pragma once
namespace w {
namespace {
int f();
int f(int);
struct Later;
int read(const Later&);
template <class T, class U = int> T twice(T);
template <class T> T thrice(T t) { return t * 3; }
namespace deep {
int d();
}
}
inline int g() { return f() + f(2) + deep::d(); }
}
namespace {
int top();
}
inline int h() { return top(); }
