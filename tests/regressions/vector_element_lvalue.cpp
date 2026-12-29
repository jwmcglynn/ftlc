// front(), back() and at() are lvalues however the vector itself was reached.
#include <optional>
#include <string>
#include <utility>
#include <vector>
struct Op {
  int v;
  int get() & { return 1; }
  int get() const& { return 2; }
  int get() && { return 3; }
};
struct Pair { Op op; std::optional<double> d; std::string s; };
struct Data { std::vector<Pair> pairs; std::vector<Op> ops; };
struct Wrap {
  Data data;
  Data& ref() { return data; }
  Data* operator->() { return &data; }
};
int category(Op&) { return 1; }
int category(const Op&) { return 2; }
int category(Op&&) { return 3; }

int main() {
  Wrap w;
  w.data.pairs.push_back({{1}, 2.0, "a string too long for the small buffer"});
  w.data.ops.push_back({1});
  if (w.ref().pairs.front().op.get() != 1 || w.ref().pairs.back().op.get() != 1 || w->pairs.at(0).op.get() != 1) return 1;
  if (w.ref().ops.front().get() != 1 || w.ref().ops.back().get() != 1 || w->ops.at(0).get() != 1) return 2;
  if (category(w->pairs.front().op) != 1 || category(w->ops.back()) != 1) return 3;
  if (std::move(w->ops.front()).get() != 3) return 4;
  if (*w->pairs.front().d != 2.0 || w.ref().pairs.back().d.value() != 2.0) return 5;
  if (w->ops.emplace_back(Op{4}).get() != 1 || w.data.ops.emplace_back(Op{5}).get() != 1) return 7;
  std::string copy = w->pairs.front().s;
  return w.data.pairs[0].s == copy ? 0 : 6;
}
