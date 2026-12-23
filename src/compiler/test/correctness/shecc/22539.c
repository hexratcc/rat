// expect: 9
#include <stddef.h>
struct wide_bound_record { int a; int b; };
int wide_bound_quotient[3000000000U / 1000000000U];
int wide_bound_difference[0x100000003ULL - 0x100000000ULL];
int wide_bound_signed[2147483648 / 1073741824];
int wide_bound_designated[5] = {[4294967299 - 4294967296] = 7};
char wide_bound_offset[16U - offsetof(struct wide_bound_record, b)];
struct wide_bound_bits { unsigned field : 4294967299 - 4294967296; } wide_bound_bits;
int main(void) {
    int local[3000000000U / 1500000000U];
    int (*rows)[0x100000004ULL - 0x100000000ULL] = 0;
    int *literal = (int[2U]){5, 6};
    wide_bound_bits.field = 7;
    return (sizeof(wide_bound_quotient) == 3 * sizeof(int)) +
           (sizeof(wide_bound_difference) == 3 * sizeof(int)) +
           (sizeof(wide_bound_signed) == 2 * sizeof(int)) +
           (wide_bound_designated[3] == 7) +
           (sizeof(wide_bound_offset) == 12) +
           (wide_bound_bits.field == 7) +
           (sizeof(local) == 2 * sizeof(int)) +
           (sizeof(*rows) == 4 * sizeof(int)) + (literal[1] == 6);
}
