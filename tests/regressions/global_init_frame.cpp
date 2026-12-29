// Dynamic initializers whose temporaries together need more than the stack holds. Without optimization each temporary
// has its own stack space, so one function for all of them overflowed the stack before main.
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

static int live = 0, order = 0;
struct Big {
    std::string name;
    char bytes[200000];
    Big(int n) : name(std::to_string(n) + " is long enough to be allocated"), bytes{} { bytes[0] = char(n), ++live; }
    Big(const Big& o) : name(o.name) { bytes[0] = o.bytes[0], ++live; }
    ~Big() { --live; }
};
struct Item {
    int id, at;
    std::string name;
};
static Item make(const Big& a, const Big& b, std::string s) {
    return {a.bytes[0] + b.bytes[0], order++, a.name.substr(0, 1) + b.name.substr(0, 1) + s};
}
static int guarded(const Big& b) {
    try {
        if (b.bytes[0] == 3) throw std::runtime_error(b.name);
    } catch (const std::exception& e) {
        return e.what()[0];
    }
    return b.bytes[0];
}

#define FOUR(n) \
    Item a##n = make(Big(1), Big(2), "a"), b##n = make(Big(2), Big(3), "b"); \
    const Item& c##n = make(Big(3), Big(4), "c"); \
    int d##n = guarded(Big(3)) + guarded(Big(4));
FOUR(0) FOUR(1) FOUR(2) FOUR(3) FOUR(4) FOUR(5) FOUR(6) FOUR(7) FOUR(8) FOUR(9)

struct Pair {
    std::string x;
    int y;
};
auto [first, second] = Pair{Big(5).name, Big(6).bytes[0]};
std::vector<std::string> names{Big(7).name, Big(8).name, first};
auto held = [p = std::make_shared<Big>(9)] { return p->name; };
template <class T> struct Stat { static inline int item = guarded(Big(sizeof(T))); };
int used = Stat<short>::item + Stat<int>::item;

int main() {
    if (order != 30) return 1;
    if (a0.at != 0 || b0.at != 1 || c0.at != 2 || a9.at != 27 || c9.at != 29) return 2;
    if (c5.name != "34c" || a7.name != "12a" || b3.id != 5) return 3;
    if (d4 != '3' + 4 || first[0] != '5' || second != 6) return 4;
    if (names.size() != 3 || names[1][0] != '8' || names[2] != first) return 5;
    if (held()[0] != '9' || live != 1 || used != 6) return 6;
    return 0;
}
