// expect: 7
typedef signed int signed_count_t;
typedef signed char signed_delta_t;
int main(void)
{
    signed_count_t count = 8;
    signed_delta_t delta = -1;
    return count + delta;
}
