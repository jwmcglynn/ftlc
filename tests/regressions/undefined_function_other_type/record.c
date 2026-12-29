struct Record {
  int n;
};
typedef void (*Done)(struct Record*);
static void clear(int* p) { *p = 0; }
int record_run(int* n) {
  volatile Done done = (Done)clear;
  done((struct Record*)n);
  return *n;
}
