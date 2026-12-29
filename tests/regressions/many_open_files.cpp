// Streams must work when a program already has hundreds of files open, as programs that use a graphics driver do.
// Windows and WebAssembly keep the limit of 256.
#if defined(_WIN32) || defined(__wasm__)
int main() {}
#else
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <unistd.h>

#include <fstream>
#include <string>

#define CHECK(c) \
  do { \
    if (!(c)) { \
      printf("line %d: %s\n", __LINE__, #c); \
      return 1; \
    } \
  } while (0)

int main() {
  struct rlimit limit;
  CHECK(getrlimit(RLIMIT_NOFILE, &limit) == 0);
  if (limit.rlim_cur < 800) {
    limit.rlim_cur = 800;
    CHECK(setrlimit(RLIMIT_NOFILE, &limit) == 0);
  }
  int last = 0;
  while (last < 600) CHECK((last = open("/dev/null", O_RDONLY)) >= 0);

  char path[] = "/tmp/many_open_filesXXXXXX";
  int fd = mkstemp(path);
  CHECK(fd > 600);
  FILE* out = fdopen(fd, "w");
  CHECK(out && fputs("one\ntwo\n", out) >= 0 && fclose(out) == 0);

  char line[16];
  FILE* in = fopen(path, "r");
  CHECK(in && fileno(in) > 600);
  CHECK(fgets(line, sizeof line, in) && !strcmp(line, "one\n"));
  CHECK(getc(in) == 't' && ungetc('t', in) == 't');
  CHECK(fgets(line, sizeof line, in) && !strcmp(line, "two\n"));
  CHECK(!fgets(line, sizeof line, in) && feof(in) && fclose(in) == 0);

  FILE* both = fopen(path, "r+");
  CHECK(both && fseek(both, 4, SEEK_SET) == 0 && fputs("TWO", both) >= 0 && fflush(both) == 0);
  rewind(both);
  CHECK(fgets(line, sizeof line, both) && fgets(line, sizeof line, both) && !strcmp(line, "TWO\n") && fclose(both) == 0);

  std::ifstream stream(path);
  std::string word;
  CHECK(stream >> word && word == "one" && stream >> word && word == "TWO");
  CHECK(unlink(path) == 0);

  FILE* pipe = popen("echo hello", "r");
  CHECK(pipe && fgets(line, sizeof line, pipe) && !strcmp(line, "hello\n") && pclose(pipe) == 0);
  FILE* temporary = tmpfile();
  CHECK(temporary && fclose(temporary) == 0);
  puts("ok");
}
#endif
