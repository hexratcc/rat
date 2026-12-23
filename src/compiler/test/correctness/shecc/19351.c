// expect: 8
int values(void)
{
    static int entries[3] = {[2] = 5, [0] = 3};
    return entries[0] + entries[1] + entries[2];
}
int main(void)
{
    return values();
}
