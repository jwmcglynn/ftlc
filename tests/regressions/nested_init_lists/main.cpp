// Nested braces that convert to a class through std::initializer_list, as in a JSON library: the time to compile them
// grew eightfold or so with each level.
#include <cstdio>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

struct Ref;
struct Json {
    std::string text;
    std::vector<Json> items;
    Json(int v) : text(std::to_string(v)) {}
    Json(bool v) : text(v ? "true" : "false") {}
    Json(const char* s) : text(s) {}
    Json(std::initializer_list<Ref> list);
    int count() const {
        int n = 1;
        for (const Json& i : items) n += i.count();
        return n;
    }
};
struct Ref {
    Json value;
    Ref(std::initializer_list<Ref> list) : value(list) {}
    template <class... A>
        requires std::is_constructible_v<Json, A...>
    Ref(A&&... a) : value(std::forward<A>(a)...) {}
};
Json::Json(std::initializer_list<Ref> list) : text("list") {
    for (const Ref& r : list) items.push_back(r.value);
}

Json schema() {
    return Json{{"type", "object"},
                {"properties",
                 {{"path", {{"type", "string"}}},
                  {"edits",
                   {{"type", "array"},
                    {"items",
                     {{"type", "object"},
                      {"properties",
                       {{"offset", {{"type", "integer"}, {"minimum", 0}}},
                        {"all", {{"deep", {{"deeper", {{"deepest", {{"end", true}}}}}}}}}}},
                      {"required", {"offset", "all"}}}}}}}}};
}

int main() {
    Json j = schema();
    std::printf("%d %d\n", j.count(), int(j.items.size()));
    return j.count() != 57 || j.items.size() != 2;
}
