// A std::function whose parameter is an enum, next to a function that takes an int, in a program with a C file.
#include <functional>
#include "part.h"
enum class Entity : int {};
static int plain(int v) { return v * 3; }
static int entity(Entity e) { return static_cast<int>(e) + 1; }
int (*volatile plain_ptr)(int) = plain;
int (*volatile entity_ptr)(Entity) = entity;
std::function<int(Entity)> by_entity = entity;
std::function<int(int)> by_int = plain;
std::function<int(Color)> by_color = c_color;
std::function<int(const Point*)> by_point = c_read;
std::function<int(Color)> by_hidden = c_get();
int main() {
  Point p{9};
  if (plain_ptr(2) != 6 || entity_ptr(Entity{4}) != 5) return 1;
  if (by_entity(Entity{4}) != 5 || by_int(2) != 6) return 2;
  if (by_color(Green) != 20 || by_point(&p) != 9 || by_hidden(Green) != 101) return 3;
  return c_get()(Red) == 100 ? 0 : 4;
}
