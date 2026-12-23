// expect: 1
enum conditional_wide_rank { first = 1 ? -1LL : 1U,
                             second = first + 1U };
int main(void) { return (first < 0) + second; }
