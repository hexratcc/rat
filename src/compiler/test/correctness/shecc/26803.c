// expect: 42
int main()
{
    int arr[3];
    arr[0] = 0;
    arr[1] = 0;
    arr[2] = 0;
    int *ptr = arr;
    ptr[0] = 10;
    ptr[1] = 20;
    ptr[2] = 12;
    return ptr[0] + ptr[1] + ptr[2];
}
