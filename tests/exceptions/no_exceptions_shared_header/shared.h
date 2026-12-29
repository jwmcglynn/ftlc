#pragma once
#include <vector>
inline int At(const std::vector<int>& v, int i) { return v.at(i); }
template <class T> int TAt(const std::vector<T>& v, int i) { return v.at(i); }
