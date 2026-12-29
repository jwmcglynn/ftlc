#include "lib.h"
int main(void) {
    init();
    Conf conf;
    conf = lib.hints.conf;
    Win win = {conf, 0};
    lib.first = &win;
    return lib.first->conf.major == 4 ? 0 : 1;
}
