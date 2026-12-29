// Blocks given to the system: called later, on threads that it made, with what they captured.
#if defined(__APPLE__)
#include <atomic>
#include <functional>
#include <memory>
#include <iostream>
#include <mutex>
#include <pthread.h>
#include <stdio.h>
#include <string>
#include <thread>
#include <unistd.h>
extern "C" __attribute__((import_module("/usr/lib/libSystem.B.dylib"), import_name("dlsym"))) void* system_dlsym(void*, const char*);
template <class F> static F* find(const char* name) { return reinterpret_cast<F*>(system_dlsym((void*)-2, name)); }
using Work = void (^)(void);
typedef int (^Compare)(const void*, const void*);
static void run_async(void* queue, Work work) { find<void(void*, void (^)(void))>("dispatch_async")(queue, work); }
static void run_sync(void* queue, void (^work)(void)) { find<void(void*, Work)>("dispatch_sync")(queue, work); }
static int pick(const std::function<int(int)>&) { return 1; }
static int pick(int (^)(int)) { return 2; }
static thread_local std::string name = "fresh";
struct Watch {
  std::atomic<int>* gone = nullptr;
  ~Watch() { if (gone) ++*gone; }
};
static thread_local Watch leaving;
enum class Order : signed char { Less = -1, Same, More };
// Runs the block on a new thread of the system's and waits for the end of the thread.
static void* run_thread(Work work) {
  void *thread = nullptr, *result = nullptr;
  find<int(void**, void*, void*, void*)>("pthread_create")(&thread, nullptr, reinterpret_cast<void**>(work)[2], reinterpret_cast<void*>(work));
  find<int(void*, void*)>("pthread_join")(thread, &result);
  return result;
}
static int failed;
#define CHECK(x) ((x) ? (void)0 : (void)(printf("line %d: %s\n", __LINE__, #x), failed = 1))
int main() {
  auto* create = find<void*(const char*, void*)>("dispatch_queue_create");
  void* queue = create("test", nullptr);
  void* done = find<void*(long)>("dispatch_semaphore_create")(0);
  auto* signal = find<long(void*)>("dispatch_semaphore_signal");
  auto* wait = find<long(void*, unsigned long)>("dispatch_semaphore_wait");
  // the block and the string that it holds outlive this scope
  auto kept = std::make_shared<std::string>("a string that is too long to fit inside the object");
  std::weak_ptr<std::string> watched = kept;
  static std::string seen;
  static std::thread::id where;
  static std::recursive_mutex mutex;
  static bool locked;
  {
    std::string text = *kept + "!";
    std::lock_guard hold(mutex);
    run_async(queue, ^{
      name += " thread";
      seen = text + name + std::to_string(kept.use_count() > 0);
      where = std::this_thread::get_id();
      locked = mutex.try_lock();
      signal(done);
    });
    wait(done, ~0ul);
  }
  CHECK(seen == *kept + "!fresh thread1");
  CHECK(where != std::this_thread::get_id());
  CHECK(!locked);
  CHECK(name == "fresh");
  __block std::function<int(int)> twice = [](int n) { return 2 * n; };
  int got = 0, *out = &got;
  run_sync(queue, ^(void) { *out = twice(21); });
  CHECK(got == 42);
  kept.reset();
  run_sync(queue, ^{});
  CHECK(watched.expired());
  // a block that returns a value
  int v[] = {5, 3, 9, 1};
  find<void(void*, unsigned long, unsigned long, Compare)>("qsort_b")(v, 4, sizeof(int), ^(const void* a, const void* b) {
    return *(const int*)a - *(const int*)b;
  });
  CHECK(v[0] == 1 && v[1] == 3 && v[2] == 5 && v[3] == 9);
  find<void(void*, unsigned long, unsigned long, Compare)>("qsort_b")(v, 4, sizeof(int), ^int(const void* a, const void* b) {
    return *(const int*)b - *(const int*)a;
  });
  CHECK(v[0] == 9 && v[3] == 1);
  run_sync(queue, ^void { *out = 5; });
  CHECK(got == 5);
  // many threads that allocate at once
  static std::atomic<long> sum;
  void* global = find<void*(long, unsigned long)>("dispatch_get_global_queue")(0, 0);
  find<void(unsigned long, void*, void (^)(unsigned long))>("dispatch_apply")(2000, global, ^(unsigned long k) {
    std::string s(k % 700, 'x');
    s += std::to_string(k);
    sum += long(s.size());
  });
  long want = 0;
  for (unsigned long k = 0; k < 2000; ++k) want += long(k % 700 + std::to_string(k).size());
  CHECK(sum == want);
  CHECK(pick(^(int n) { return n; }) == 2);
  CHECK(pick([](int n) { return n; }) == 1);
  CHECK((6 ^ 3) == 5);
  // a small result fills the register
  auto order = [](Order (^f)(int)) { return reinterpret_cast<int (*)(void*, long)>(reinterpret_cast<void**>(f)[2])(reinterpret_cast<void*>(f), 0); };
  CHECK(order(^(int) { return Order::Less; }) == -1);
  // what a reference refers to is not copied
  int changed = 1, &same = changed;
  run_sync(queue, ^{ same += 1; });
  CHECK(changed == 2);
  // a pointer that is __block is const, what it points to is not
  __block int* target = &changed;
  run_sync(queue, ^{ *target = 9; });
  CHECK(changed == 9);
  // thread-local objects go when the system's thread ends, also through pthread_exit
  static std::atomic<int> gone;
  run_thread(^{ leaving.gone = &gone; });
  CHECK(gone == 1);
  CHECK(run_thread(^{ leaving.gone = &gone; pthread_exit(&gone); }) == &gone);
  CHECK(gone == 2);
  // the streams of several threads
  int ends[2], old = dup(0);
  CHECK(!pipe(ends) && write(ends[1], "first\nsecond\n", 13) == 13 && !close(ends[1]) && dup2(ends[0], 0) == 0);
  static char line[16], other[16];
  CHECK(fgets(line, sizeof line, stdin));
  run_sync(global, ^{});
  run_thread(^{ (void)!fgets(other, sizeof other, stdin); });
  CHECK(line == std::string("first\n") && other == std::string("second\n"));
  dup2(old, 0);
  std::cout.flush();
  CHECK(!pipe(ends));
  old = dup(1), dup2(ends[1], 1), close(ends[1]);
  find<void(unsigned long, void*, void (^)(unsigned long))>("dispatch_apply")(2000, global, ^(unsigned long) { std::cout << "0123456789\n"; });
  std::cout.flush();
  dup2(old, 1);
  long bytes = 0, more;
  for (char part[4096]; (more = read(ends[0], part, sizeof part)) > 0;) bytes += more;
  CHECK(bytes == 22000);
  Work none = nullptr;
  CHECK(!none);
  return failed;
}
#else
int main() { return 0; }
#endif
