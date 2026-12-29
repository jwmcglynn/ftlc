// Profilers capture the stack through <unwind.h>. A walk reports at least the caller, inside this program.
#include <limits.h>
#include <stdint.h>
#include <unwind.h>
struct State {
  uintptr_t frames[4];
  int count;
};
static _Unwind_Reason_Code record(struct _Unwind_Context* context, void* arg) {
  State* state = static_cast<State*>(arg);
  if (state->count == 4) return _URC_END_OF_STACK;
  state->frames[state->count++] = _Unwind_GetIP(context);
  return _URC_NO_REASON;
}
__attribute__((noinline)) int capture(State* state) { return _Unwind_Backtrace(record, state); }
int main() {
  State state = {};
  int code = capture(&state);
  char host[_POSIX_HOST_NAME_MAX], login[_POSIX_LOGIN_NAME_MAX];
  if (sizeof host != 255 || sizeof login != 9) return 2;
  return code != _URC_NO_REASON && state.count >= 1 && state.frames[0] != 0 ? 0 : 1;
}
