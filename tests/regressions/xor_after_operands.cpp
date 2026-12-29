// '^' stays an exclusive or behind everything that can end an operand, also where blocks are understood.
template <class T> constexpr int number = 6;
template <class T> struct Box {};
template <class T> constexpr int nested = 5;
template <class... A> int left(A... a) { return (... ^ a); }
template <class... A> int right(A... a) { return (a ^ ... ^ 1); }
struct Bits {
  int v;
  Bits operator^(Bits o) const { return {v ^ o.v}; }
};
int main() {
  int a[] = {1, 2, 4}, *p = a, i = 3;
  if ((*p++ ^ 8) != 9 || p != a + 1) return 1;
  if ((i-- ^ 3) != 0 || i != 2) return 2;
  if ((number<int> ^ 1) != 7) return 3;
  if ((nested<Box<int>> ^ 1) != 4) return 4;
  if (left(1, 2, 4) != 7 || right(2, 4) != 7) return 5;
  if ((a[0] ^ a[1]) != 3 || ((i) ^ (3)) != 1 || (sizeof(int) ^ 1) != 5) return 6;
  if ((Bits{6} ^ Bits{3}).v != 5 || Bits{6}.operator^({3}).v != 5) return 7;
  if (("ab"[0] ^ 'a') != 0 || (true ^ true) || (1.0 > 0 ^ 1)) return 8;
  return 0;
}
