#pragma once
struct B { virtual int get() = 0; };
extern B* last;
template <class T> struct D : B { int get() override { return T().v(); } };
template <class T> struct Holder { ~Holder() { last = new D<T>; } };
void touch();
