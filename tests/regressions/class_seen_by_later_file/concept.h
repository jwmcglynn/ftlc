#pragma once
class Hidden;
template <class T> concept Complete = requires { sizeof(T); };
template <class T> concept CompleteBase = requires(T t) { sizeof(*t); };
template <Complete T> constexpr int pick(T*) { return 1; }
constexpr int pick(...) { return 2; }
