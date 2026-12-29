int Api();
int Standalone();
int After();
int main() { return Api() == 5 && Standalone() == 14 && After() == 2 ? 0 : 1; }
