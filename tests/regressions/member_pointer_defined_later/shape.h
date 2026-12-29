#include <optional>
struct Element {
  double x = 0;
};
struct Line : Element {
  void set_x(std::optional<double> v);
};
struct Gradient : Element {
  void set_x(std::optional<double> v);
};
double parse(Gradient g, Line l, std::optional<double> v);
