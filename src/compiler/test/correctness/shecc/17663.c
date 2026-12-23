// expect: 0
_Bool bool_from_pointer = (char *) 4;
_Bool bool_from_null = (char *) 0;
_Bool bool_from_wide = (char *) 256;
int main(void)
{
    return bool_from_pointer != 1 || bool_from_null != 0 || bool_from_wide != 1;
}
