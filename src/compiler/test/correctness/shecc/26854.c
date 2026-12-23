// expect: 777
int main()
{
    int value = 777;
    int *ptr1 = &value;
    int **ptr2 = &ptr1;
    int ***ptr3 = &ptr2;
    return ***(ptr3 + 0);
}
