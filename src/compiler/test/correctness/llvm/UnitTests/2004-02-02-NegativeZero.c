// expect: 0
// output:
//| -0.000000 -0.000000
//| 0.000000 0.000000
//| negzero = -0.000000  poszero = 0.000000
extern int printf(const char *str, ...);
void test(double X) {
  printf("%f %f\n", -0.0 - X, -X);
}
int main() {
  test(+0.0);
  test(-0.0);
  printf("negzero = %f  poszero = %f\n", -0.0, +0.0);
  return 0;
}
