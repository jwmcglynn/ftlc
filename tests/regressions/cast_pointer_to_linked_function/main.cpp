// A C function that C++ declares with another parameter type is defined, also when called through a cast pointer.
struct S {
  int n;
};
extern "C" int get(const S*);
int main() {
  S s{0};
  int (*volatile f)(void*) = (int (*)(void*))get;
  return f(&s);
}
