// The name of a typedef may be in parentheses, also when an outer scope has a type of that name.
struct A {};
struct S { int v; };

namespace n {
typedef int(A)(S&);
typedef int(Two)(int), (*Three)(int);
int first(S& s) { return s.v; }
int twice(int x) { return 2 * x; }
}  // namespace n

namespace m {
int(A)(S& s) { return s.v + 1; }
}  // namespace m

struct B {
    typedef int(A)(S&);
    typedef int(S)[3];
};

int main() {
    typedef int(A)(S&);
    S s{5};
    A* here = n::first;
    n::A* there = n::first;
    B::A* member = m::A;
    n::Two* two = n::twice;
    n::Three three = n::twice;
    B::S array = {1, 2, 3};
    typedef void Takes(int(A));  // a parameter: a function that takes an A, not a parameter named A
    static_assert(!__is_same(Takes, void(int)));
    return here(s) == 5 && there(s) == 5 && member(s) == 6 && two(4) == 8 && three(5) == 10 && array[2] == 3 ? 0 : 1;
}
