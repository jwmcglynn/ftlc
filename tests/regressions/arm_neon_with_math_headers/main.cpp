int cmath_after();
int cmath_before();
int math_h_after();
int math_h_before();
int stdfloat_after();
int stdfloat_before();
int all_after();
int all_before();

int main() {
    return cmath_after() << 0
        | cmath_before() << 1
        | math_h_after() << 2
        | math_h_before() << 3
        | stdfloat_after() << 4
        | stdfloat_before() << 5
        | all_after() << 6
        | all_before() << 7;
}
