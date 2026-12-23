// expect: 15
int values(void)
{
    static int entries[3] = {4, 5, 6};
    return entries[0] + entries[1] + entries[2];
}
int main(void)
{
    return values();
}
