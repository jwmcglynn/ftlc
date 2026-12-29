#include <string_view>
#include <vector>
#if defined(__cpp_exceptions) || defined(__EXCEPTIONS) || __has_feature(cxx_exceptions)
#error exceptions are off in this file
#endif
int At(const std::vector<int>& v, int i) { return v.at(i); }
std::string_view Cut(std::string_view s, int i) { return s.substr(i); }
