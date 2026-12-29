#include "public.h"
int call() { stream s = {nullptr, 1}; return start(&s, 1) * 100 + only_here(5) * 10 + shared_static(&s); }
