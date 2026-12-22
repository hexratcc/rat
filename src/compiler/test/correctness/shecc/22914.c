// expect: 13
enum enum_scope { scoped_value = 3 };
int main(void)
{
    int before = scoped_value;
    {
        enum enum_scope { scoped_value = 5, scoped_count = scoped_value + 1 };
        enum enum_scope values[scoped_count];
        int nested = scoped_value + scoped_count;
        int converted = (enum enum_scope) scoped_count;
        if (nested != 11 || converted != 6 || sizeof(enum enum_scope) != 4)
            return 1;
    }
    return before + scoped_value + 7;
}
