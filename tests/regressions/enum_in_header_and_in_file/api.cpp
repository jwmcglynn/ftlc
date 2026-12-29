#include "only_once.h"
#include "result.h"
Result Make(int lost) { return lost ? kLost : kOk; }
int Api() { return Lost(Make(1)) + sizeof(Result) + (MODE_A - 1); }
Status GetStatus(int* handle) {
  *handle = 10;
  return STATUS_OK;
}
