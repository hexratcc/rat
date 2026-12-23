// expect: 0
typedef int* IntPtr;

int main()
{
    IntPtr p = (IntPtr){0};
    return p ? 1 : 0;
}
