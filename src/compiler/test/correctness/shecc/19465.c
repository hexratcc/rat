// expect: 6
int run_once(void)
{
    int total = 0;
    for (static int count = 1; count < 4; count++)
        total += count;
    return total;
}
int main(void)
{
    return run_once() + run_once();
}
