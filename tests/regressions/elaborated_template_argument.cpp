// An elaborated template-id may be the last argument before '>>'.
template <class T, class B> struct Offset { int v; };
struct Small { template <class T, class B> using To = Offset<T, B>; };
template <class Types> struct Table;
template <class Types> struct Entry { typename Types::template To<int, struct Table<Types>> at; };
template <class Types> struct Table { Entry<Types> entry; };
int main() { Table<Small> t{}; return t.entry.at.v; }
