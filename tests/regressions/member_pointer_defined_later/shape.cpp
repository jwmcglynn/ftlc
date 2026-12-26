#include "shape.h"
void Line::set_x(std::optional<double> v) { x = v.value_or(0); }
void Gradient::set_x(std::optional<double> v) { x = 3 * v.value_or(0); }
