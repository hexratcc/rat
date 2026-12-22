// expect: 4
int run_once(void)
{
    int total = 0;
    for (static int count = 1, step = 2; count < 5; count += step)
        total += count;
    return total;
}
int main(void)
{
    return run_once() + run_once();
}
