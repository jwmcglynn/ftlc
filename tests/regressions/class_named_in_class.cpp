// 'class Name*' in a class declares Name in the namespace around it, also when a class elsewhere has the name.
namespace other { namespace inner { class String { public: static int x() { return 1; } }; struct Node; } }
class Item { public: int n = 2; };
namespace ours {
class Object {
 public:
  class String* text() const;
  struct Node* next = nullptr;
  union Value* value = nullptr;
  enum { Kind };
};
}
inline ours::String* ours::Object::text() const { return nullptr; }
namespace ours {
template <class T> struct Copying : Object { T* self() { return static_cast<T*>(this); } };
class String : public Copying<String> {
 public:
  int n = 3;
  class Item* item = nullptr;  // the global one
};
struct Node { int n = 4; String* s = nullptr; };
union Value { int n; char c; };
}
struct Outer {
  struct Inner* in = nullptr;
  struct Node { int n = 5; } node;
};
struct Inner { int n = 6; };
int main() {
  ours::String s;
  Item item;
  ours::Node node;
  ours::Value value{7};
  Inner in;
  Outer o;
  s.item = &item, s.next = &node, s.value = &value, o.in = &in;
  if (s.text() || s.self()->n != 3 || s.item->n != 2) return 1;
  if (s.next->n != 4 || s.value->n != 7 || o.in->n != 6 || o.node.n != 5) return 2;
  return other::inner::String::x() - 1;
}
