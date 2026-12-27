// The pseudo-terminal functions come from stdlib.h.
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
int main() {
  int fd = posix_openpt(O_RDWR | O_NOCTTY);
  if (fd < 0) return 0;  // No pseudo-terminals here.
  if (grantpt(fd) || unlockpt(fd)) return 1;
  const char* name = ptsname(fd);
  return name && !std::strncmp(name, "/dev/", 5) && !close(fd) ? 0 : 2;
}
