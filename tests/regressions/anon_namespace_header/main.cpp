namespace w { int first(); int second(); }
int main() { return w::first() == 12 && w::second() == 22 ? 0 : 1; }
