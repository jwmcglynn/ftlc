// The library's structure is the same one in all files.
#include <array>
#include <csignal>
namespace N {
std::array<struct sigaction, 3>& previous() {
    static std::array<struct sigaction, 3> a;
    return a;
}
int install(int s) {
    struct sigaction action = {};
    action.sa_handler = SIG_DFL;
    return sigaction(s, &previous()[0], nullptr) + sigaction(s, &action, &previous()[1]);
}
}
