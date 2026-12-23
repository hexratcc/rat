// expect: 0
int a = 1, b = 2; int *const arr[2] = {&a, &b}; int *const arr2[2] = {&b, &a}; typedef int *const cip; typedef cip (*crow_t)[2]; int main(void) { int *const (*r)[2] = &arr; r = &arr2; return 0; }
