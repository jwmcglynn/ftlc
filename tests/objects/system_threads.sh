#!/bin/sh
# system_threads.sh <ftlc>: signals on threads that macOS made, here the workers of a dispatch queue.
set -e
ftlc=$1
[ "$(uname)" = Darwin ] || { echo "skipped: not macOS"; exit 0; }
dir=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
export FTLC_NOCACHE=1

# The library raises the signal on a thread that has not run any code of the program yet.
cat > raise.c <<'E1'
#include <dispatch/dispatch.h>
#include <stdlib.h>
static void work(void* call) { call ? ((void (*)(void))call)() : abort(); }
void run_on_worker(void (*call)(void)) { dispatch_async_f(dispatch_get_global_queue(0, 0), (void*)call, work); }
E1
clang -dynamiclib raise.c -o libraise.dylib -install_name "$dir/libraise.dylib"

cat > main.cpp <<'E1'
#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <unistd.h>
extern "C" void run_on_worker(void (*call)());
thread_local int calls = 0;
void handler(int) {
    errno = 0;
    _exit(++calls == 1 ? 42 : 1);
}
void abort_here() { abort(); }
int main(int argc, char** argv) {
    if (argv[1][0] == 'h') signal(SIGABRT, handler);
    run_on_worker(argv[1][1] == 's' ? nullptr : abort_here);
    sleep(5);
    return 2;
}
E1
for o in -O0 -O3; do
  "$ftlc" -std=c++20 $o main.cpp -L. -lraise -o main
  for case in hs:42 hp:42 ds:134 dp:134; do
    rc=0
    ./main "${case%:*}" 2> /dev/null || rc=$?
    [ $rc = "${case#*:}" ] || { echo "$o ${case%:*}: exit status $rc, not ${case#*:}"; exit 1; }
  done
done
echo passed
