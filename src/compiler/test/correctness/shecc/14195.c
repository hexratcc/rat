// expect: 0
int function_designator_condition(void) { return 1; }
int main(void)
{
    if (function_designator_condition)
        return 0;
    return 1;
}
