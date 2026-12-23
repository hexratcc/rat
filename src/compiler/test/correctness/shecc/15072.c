// expect: 10
int main(void)
{
    int a = 0;
    int *p = &a;
    for (int k = 0; k < 5; k++) {
        *p = *p + 1;
        a = a + 1;
    }
    return a;
}
