// An argument that only converts to std::vector or std::function does not match a template's std::vector<T> or
// std::function<T>, also when another argument gives T
#include <functional>
#include <string>
#include <vector>

struct Json {
    std::vector<std::string> v;
    Json() = default;
    Json(const std::vector<std::string>& from) : v(from) {}
    template <class T> operator T() const { return T{}; }
    bool operator==(const Json& o) const { return v.size() == o.v.size(); }
};

template <class T> int two(const std::vector<T>&, const std::vector<T>&) { return 1; }
int two(const Json&, const std::vector<int>&) { return 2; }
int two(const std::vector<int>&, const Json&) { return 3; }
template <class T> int call(const std::function<T(T)>&, const std::vector<T>&) { return 1; }
template <class F> int call(const F&, const Json&) { return 2; }
template <class T> int given(const std::vector<T>&, const std::vector<T>&) { return 1; }

int main() {
    const Json j;
    const std::vector<std::string> none, one{"a"};
    if (!(j == none) || !(none == j) || j == one || j != none) return 1;
    std::vector<int> ints;
    if (two(j, ints) != 2 || two(ints, j) != 3 || two(ints, ints) != 1) return 2;
    if (call([](int i) { return i; }, Json()) != 2) return 3;
    std::function<int(int)> f = [](int i) { return i; };
    if (call(f, ints) != 1) return 4;
    // T is given: now the argument may convert
    return given<int>(ints, j) == 1 && given<int>({1, 2}, {3}) == 1 ? 0 : 5;
}
