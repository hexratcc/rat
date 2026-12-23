// expect: 12
int bump(int *value) { *value += 1; return *value; }
int scale(int value) { return value * 3; }
int main(void)
{
    int value = 0;
    bump(&value), bump(&value);
    return scale(value) + bump(&value) + value;
}
