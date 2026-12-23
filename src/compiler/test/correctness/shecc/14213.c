// expect: 0
int function_designator_or(void) { return 1; }
int main(void)
{
    if (function_designator_or || 0)
        return 0;
    return 1;
}
