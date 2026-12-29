// Without <execinfo.h> the names of its functions belong to the program.
#include <string>
std::string backtrace(int depth) { return std::string(depth, 'x'); }
struct backtrace_symbols { int v = 4; };
int main() { return backtrace(3) == "xxx" && backtrace_symbols{}.v == 4 ? 0 : 1; }
