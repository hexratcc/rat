// expect: 6
int postfix_object;
typedef char cast_byte;
struct wide_inc_rec;
typedef struct wide_inc_rec wide_inc_t;
struct wide_inc_rec *wide_inc_ptr;
wide_inc_t *wide_inc_typedef_ptr;
unsigned long long postfix_value =
    sizeof postfix_object++ == sizeof(int) ? 0x100000000ULL : 1U;
unsigned long long cast_true =
    sizeof((cast_byte)postfix_object) == 1 ? 0x100000000ULL : 1U;
unsigned long long cast_false =
    sizeof((cast_byte)postfix_object) != 1 ? 0x100000000ULL : 1U;
unsigned long long incomplete_pointer =
    sizeof wide_inc_ptr == sizeof(void *) ? 0x100000000ULL : 1U;
unsigned long long incomplete_typedef_pointer =
    sizeof wide_inc_typedef_ptr != sizeof(void *) ? 0x100000000ULL : 1U;
int main(void) {
    return (postfix_value == 0x100000000ULL) + (postfix_object == 0) +
           (cast_true == 0x100000000ULL) + (cast_false == 1ULL) +
           (incomplete_pointer == 0x100000000ULL) +
           (incomplete_typedef_pointer == 1ULL);
}
