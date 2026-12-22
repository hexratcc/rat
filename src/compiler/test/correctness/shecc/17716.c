// expect: 0
#include <stddef.h>
struct wide_address_holder { int tag; char *where; };
enum { wide_address_negative = -8 };
int *wide_address_scalar = (int *) 0x100000010;
char *wide_address_all_ones = (char *) 0xFFFFFFFFFFFFFFFFULL;
char *wide_address_minus_one = (char *) -1;
char *wide_address_enum = (char *) wide_address_negative;
int *wide_address_offset = (int *) 0x100000010 + 2;
char *wide_address_grouped = (char *) (0x100000000ULL + 5);
char *wide_address_cast = (char *) (unsigned long long) 0x200000003ULL;
int *wide_address_array[] = {(int *) 0x300000004, 0, (int *) 8};
struct wide_address_holder wide_address_record = {1, (char *) 0x400000005};
struct wide_address_holder wide_address_offsetof = {
    2, (char *) offsetof(struct wide_address_holder, where)};
char *wide_address_from(unsigned long long value)
{
    return (char *) value;
}
int main(void)
{
    static char *wide_address_static = (char *) 0x500000006;
    return ((char *) wide_address_scalar !=
            wide_address_from(0x100000010ULL)) +
           (((unsigned long long) wide_address_scalar >> 32) !=
            (sizeof(char *) == 8)) +
           (wide_address_all_ones != wide_address_from(0xFFFFFFFFFFFFFFFFULL)) +
           (wide_address_minus_one != wide_address_from(-1LL)) +
           (wide_address_enum != wide_address_from(-8LL)) +
           ((char *) wide_address_offset !=
            wide_address_from(0x100000010ULL + 2 * sizeof(int))) +
           (wide_address_grouped != wide_address_from(0x100000005ULL)) +
           (wide_address_cast != wide_address_from(0x200000003ULL)) +
           ((char *) wide_address_array[0] !=
            wide_address_from(0x300000004ULL)) +
           (wide_address_array[1] != 0) +
           ((char *) wide_address_array[2] != wide_address_from(8)) +
           (wide_address_record.where != wide_address_from(0x400000005ULL)) +
           (wide_address_offsetof.where !=
            wide_address_from(offsetof(struct wide_address_holder, where))) +
           (wide_address_static != wide_address_from(0x500000006ULL));
}
