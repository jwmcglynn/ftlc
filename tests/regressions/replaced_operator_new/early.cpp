// Uses only the library, so nothing in this file looks for a replacement.
#include <memory>
#include <string>
extern long g_total, g_foreign;
struct Item {
  std::string text = "a text that is too long to be stored inline";
  double more[40];
};
int Early() {
  long total = g_total;
  { auto p = std::make_unique<Item>(); auto q = std::make_unique<Item[]>(3); auto s = std::make_shared<Item>(); }
  return g_total - total >= 8 ? 0 : 1;
}
