// expect: 0
char flags[64];
void clear(int step)
{
    for (int k = 0; k < 64; k += step)
        flags[k] = 0;
}
int main()
{
    flags[5] = 1;
    clear(5);
    return flags[5];
}
