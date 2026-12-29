// Copies and moves of classes with a const member that is a vector of vectors.
#include <string>
#include <utility>
#include <vector>

using Lines = std::vector<std::string>;

template <class T> struct Matcher {
    template <class I> Matcher(I first, I last) : items(first, last) {}
    const std::vector<T> items;
};
template <class M> struct Holder {
    explicit Holder(M m) : matcher(std::move(m)) {}
    const M matcher;
};
template <class M> Holder<M> hold(M m) { return Holder<M>(std::move(m)); }

template <class T> int check(const T& value) {
    std::vector<T> v{value, value, value};
    Matcher<T> m(v.begin(), v.end());
    Matcher<T> copy = m;
    auto h = hold(m);
    auto moved = hold(std::move(m));
    return copy.items != v || h.matcher.items != v || moved.matcher.items != v
        || &h.matcher.items[0] == &copy.items[0];
}

int main() {
    if (check(1)) return 1;
    if (check(std::string("a string that does not fit in place"))) return 2;
    if (check(std::vector<int>{1, 2})) return 3;
    if (check(Lines{"a", "a string that does not fit in place"})) return 4;
    if (check(std::vector<Lines>{{"a"}, {}, {"b", "c"}})) return 5;
}
