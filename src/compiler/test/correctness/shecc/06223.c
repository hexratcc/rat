// expect: 0
typedef int *const cip;
typedef cip (*crow_t)[2];
int a = 1, b = 2;
cip arr[2] = {&a, &b};
int main(void)
{
    crow_t r = &arr;
    return 0;
}
