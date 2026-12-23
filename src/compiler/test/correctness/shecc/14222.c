// expect: 0
int function_designator_not(void) { return 1; }
int main(void)
{
    if (!function_designator_not)
        return 1;
    return 0;
}
