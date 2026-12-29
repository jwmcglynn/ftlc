#pragma once
enum Result { kOk = 0, kLost = -4, kMax = 0x7fffffff };
inline int Lost(Result r) { return r == kLost; }
extern "C" {
typedef enum Status { STATUS_OK = 0, STATUS_MAX = 0x7fffffff } Status;
Status GetStatus(int* handle);
}
