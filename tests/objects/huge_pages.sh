#!/bin/sh
# Programs do not ask for huge pages, and those that ftlc starts have the same huge page setting as without ftlc
set -e
ftlc=$1
grep -q THP_enabled /proc/self/status 2> /dev/null || { echo "skipped: Linux only"; exit 0; }
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
echo '#include <stdio.h>
#include <string.h>
int main(void) {
    char line[256];
    FILE* f = fopen("/proc/self/status", "r");
    while (fgets(line, sizeof line, f))
        if (!strncmp(line, "THP_enabled", 11)) fputs(line, stdout);
    return 0;
}' > shows.c
want=$(grep THP_enabled /proc/self/status)
"$ftlc" shows.c -o shows
[ "$(./shows)" = "$want" ]
[ "$("$ftlc" run shows.c)" = "$want" ] || { echo "ftlc run changes the setting"; exit 1; }

# also when the user has switched huge pages off
echo '#include <sys/prctl.h>
#include <unistd.h>
int main(int argc, char** argv) {
    prctl(41, 1L, 0L, 0L, 0L);
    execvp(argv[1], argv + 1);
    return 1;
}' > without.c
"$ftlc" without.c -o without
[ "$(./without "$ftlc" run shows.c)" = "$(./without ./shows)" ] || { echo "ftlc run switches huge pages on"; exit 1; }
# "hg" marks memory that a program wants huge pages for
cat > asks.cpp << 'END'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
int main() {
    static char* kept[100000];
    for (int i = 0; i < 100000; i++) memset(kept[i] = (char*)malloc(1000), 1, 1000);
    char* large = (char*)malloc(64 << 20);
    memset(large, 1, 64 << 20);
    std::vector<int> numbers(16 << 20, 1);
    char line[1024];
    int asked = 0;
    FILE* f = fopen("/proc/self/smaps", "r");
    while (fgets(line, sizeof line, f))
        if (!strncmp(line, "VmFlags", 7) && strstr(line, " hg")) asked++;
    printf("%d %d\n", asked, large[5] + kept[99999][3] + numbers[7]);
    return 0;
}
END
"$ftlc" asks.cpp -o asks
[ "$(./asks)" = "0 3" ] || { echo "a program asks for huge pages: $(./asks)"; exit 1; }
echo pass
