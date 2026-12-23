// expect: 3
int next_zeroed(void)
{
    static int count;
    return count++;
}
int main(void)
{
    return next_zeroed() + next_zeroed() + next_zeroed();
}
