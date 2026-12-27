// __has_feature and __has_extension also work outside of #if.
int main() {
  constexpr bool sanitizer = __has_feature(thread_sanitizer);
  constexpr bool lambdas = __has_feature(cxx_lambdas);
  return !sanitizer && lambdas && __has_extension(cxx_auto_type) ? 0 : 1;
}
