// A function that is declared, named in a template argument and never defined or called is not an error, even when a
// C file calls through a cast function pointer.
struct A;
struct B {
  int n;
};
extern "C" {
void a_done(A*);
void b_done(B*);
int record_run(int*);
}
void b_done(B* b) { b->n = 0; }

template <class T, void (*Done)(T*)> struct Table {
  static constexpr auto done = Done;
};
template <class T> struct Traits;
template <> struct Traits<A> : Table<A, &a_done> {};
template <> struct Traits<B> : Table<B, &b_done> {};

int main() {
  B b{5};
  Traits<B>::done(&b);
  int n = 7;
  return b.n + record_run(&n);
}
