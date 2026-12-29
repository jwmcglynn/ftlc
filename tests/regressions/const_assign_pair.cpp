// A pair with a reference can be assigned when its const member has an operator= for const objects: its own, a
// template, or one of its base.
#include <cstdio>
#include <utility>

struct Proxy {
    int* p;
    const Proxy& operator=(const Proxy& o) const {
        *p = *o.p;
        return *this;
    }
};

struct Generic {
    int* p;
    template <class T>
    const Generic& operator=(const T& o) const {
        *p = *o.p;
        return *this;
    }
};

template <class T>
bool assigns() {
    int i = 0, j = 1, x = 2, y = 3;
    std::pair<int&, const T> a(i, T{&x});
    std::pair<int&, const T> b(j, T{&y});
    a = b;
    return i == 1 && x == 3;
}

template <class Inner>
bool assigns_nested() {
    int v[6] = {0, 1, 2, 3, 4, 5};
    const Inner c(v[1], v[2]), d(v[4], v[5]);
    std::pair<int&, Inner> a(v[0], c), b(v[3], d);
    a = b;
    return v[0] == 3 && v[1] == 4 && v[2] == 5;
}

template <class T>
bool assigns_const_pair() {
    int v[4] = {0, 1, 2, 3};
    const std::pair<int&, T> a(v[0], T{&v[1]}), b(v[2], T{&v[3]});
    a = b;
    std::pair<int&, const std::pair<int&, T>> c(v[0], a), d(v[1], b);
    v[0] = 5, v[1] = 6, v[2] = 7, v[3] = 8;
    c = d;
    return v[0] == 7 && v[1] == 8;
}

struct Inherits : Proxy {
    explicit Inherits(int* q) : Proxy{q} {}
    using Proxy::operator=;
};

int main() {
    bool own = assigns<Proxy>(), generic = assigns<Generic>();
    using Refs = std::pair<int&, int&>;
    bool nested = assigns_nested<Refs>() && assigns_nested<const Refs>() && assigns_const_pair<Proxy>();
    bool inherited = assigns<Inherits>();
    std::printf("%d %d %d %d\n", own, generic, nested, inherited);
    return !(own && generic && nested && inherited);
}
