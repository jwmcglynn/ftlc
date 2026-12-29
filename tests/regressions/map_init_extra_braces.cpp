// The outer braces of {{ {k, v}, ... }} belong to the map, and the next ones to its initializer list or to a map that
// is moved from. They are not one pair with as many members as the list has.
#include <cassert>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

enum class Key { a, b, c, d, e };
struct Ids {
    unsigned first, second, third, fourth;
};
struct Table {
    std::map<int, Ids> ids;
};

int main() {
    static const std::unordered_map<Key, Ids> five = {{
        {Key::a, {1, 2, 3, 4}},
        {Key::b, {5, 6, 7, 8}},
        {Key::c, {9, 10, 11, 12}},
        {Key::d, {13, 14, 15, 16}},
        {Key::e, {17, 18, 19, 20}},
    }};
    assert(five.size() == 5 && five.at(Key::e).fourth == 20);

    std::map<int, int> three = {{{1, 2}, {3, 4}, {5, 6}}};
    assert(three.size() == 3 && three[3] == 4);
    std::map<int, int> two{{{1, 2}, {3, 4}}};
    assert(two.size() == 2 && two[3] == 4);
    std::map<int, int> one = {{1, 2}};
    assert(one.size() == 1 && one[1] == 2);
    std::map<std::string, std::string> names = {{"a", "b"}, {"c", "d"}};
    assert(names.size() == 2 && names["c"] == "d");
    std::map<std::pair<int, int>, int> nested = {{{1, 2}, 3}, {{4, 5}, 6}};
    assert((nested.size() == 2 && nested[{4, 5}] == 6));
    std::map<int, std::vector<int>> lists = {{1, {2, 3}}, {4, {}}};
    assert(lists.size() == 2 && lists[1].size() == 2 && lists[4].empty());
    Table table{{{1, {1, 2, 3, 4}}, {2, {5, 6, 7, 8}}}};
    assert(table.ids.size() == 2 && table.ids[2].first == 5);
    std::vector<std::pair<int, Ids>> pairs = {{{1, {1, 2, 3, 4}}, {2, {1, 2, 3, 4}}, {3, {1, 2, 3, 4}}}};
    assert(pairs.size() == 3);
}
