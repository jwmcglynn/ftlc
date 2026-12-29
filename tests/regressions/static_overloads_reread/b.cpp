#define SCALE 7
#include "scale.h"
int second_file() {
    Point p{1.5f, 2.5f};
    return truncated(p).y == 2 && truncated(4.5f) == 4 && version(1) == 7 && kVersion == 7 && single() == 7 && version(p) == 8;
}
