#include "scale.h"
int first_file();
int second_file();
extern "C" int c_file(void);
int main() {
    Point p{8.5f, 9.5f};
    return first_file() && second_file() && c_file() && truncated(p).x == 8 && kVersion == 0 && single() == 0 && version(p) == 1 ? 0 : 1;
}
