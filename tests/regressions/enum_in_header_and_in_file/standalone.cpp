// Does not include result.h: it declares the name for itself, as code does to avoid a large header.
enum Result { kMax = 0x7fffffff, kOnlyHere = 3 };
enum Mode { MODE_MAX = 0x7fffffff };
enum Status { STATUS_MAX = 0x7fffffff };
extern "C" Status GetStatus(int* handle);
int Standalone() {
  Result r = kOnlyHere;
  int handle = 0;
  return r + (kMax == 0x7fffffff) + int(GetStatus(&handle)) + handle;
}
