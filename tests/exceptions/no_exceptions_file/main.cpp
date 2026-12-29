#include <cstdio>
#include <csignal>
#include <cstdlib>
#include <stdexcept>
#include <string_view>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>
#if !defined(__cpp_exceptions)
#error exceptions are on in this file
#endif
int At(const std::vector<int>& v, int i);
std::string_view Cut(std::string_view s, int i);
template <class F> int Ends(F f) {
  int pid = fork();
  if (!pid) { std::freopen("/dev/null", "w", stderr); try { f(); } catch (const std::exception&) { _exit(3); } _exit(4); }
  int st = 0; waitpid(pid, &st, 0); return WIFSIGNALED(st) ? WTERMSIG(st) : 1000 + WEXITSTATUS(st);
}
int main() {
  std::vector<int> v{1, 2};
  if (At(v, 1) != 2 || Cut("abc", 1) != "bc") return 1;
  if (Ends([&] { At(v, 2); }) != SIGABRT) return 2;
  if (Ends([&] { Cut("abc", 4); }) != SIGABRT) return 3;
  if (Ends([&] { v.at(2); }) != 1003) return 4;
  return 0;
}
