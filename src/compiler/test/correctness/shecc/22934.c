// expect: 10
enum persistent_enum { persistent_fixed = 3 };
int next_persistent_enum(void)
{
    enum local_persistent_enum { persistent_start = 3 };
    static enum local_persistent_enum value = persistent_start;
    return value++;
}
int main(void)
{
    const enum persistent_enum fixed = persistent_fixed;
    return next_persistent_enum() + next_persistent_enum() + fixed;
}
