#include "dsp.h"
int main(){ unsigned char l8[2]={1,300%256}; unsigned short l16[2]={2,300}; Dsp d; Frame f={&d,l8,8}; Task t={&f}; init_8(&d.mc); if (run_8(&t)!=600) return 1; init_16(&d.mc); f.line=l16; return run_16(&t)==500 ? 0 : 2; }
