// expect: 0
int function_designator_logical(void) { return 1; }
int main(void)
{
    if (function_designator_logical && 1)
        return 0;
    return 1;
}
