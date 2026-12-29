#include "scale.h"
int first_file() {
    Point p{1.5f, 2.5f};
    return truncated(p).x == 1 && truncated(3.5f) == 3 && version(1) == 0 && kVersion == 0 && single() == 0 && version(p) == 1;
}
