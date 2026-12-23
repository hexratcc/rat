// expect: 42
typedef int *int_ptr;

int main(void)
{
    int x = 42;
    int_ptr p = &x;
    return *p;
}
