// expect: 30
union value { int integer; char character; };
int main(void)
{
    union value values[2] = {{10}, {20}};
    return values[0].integer + values[1].integer;
}
