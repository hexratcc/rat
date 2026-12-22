// expect: 0
struct member_address_inner { int first; char second; };
struct member_address_outer { char tag; int value; struct member_address_inner inner; };
int main(void)
{
    struct member_address_outer object;
    struct member_address_outer *pointer = &object;

    if ((char *) (&object.value + 1) - (char *) &object.value != sizeof(int))
        return 1;
    if ((char *) (&pointer->inner + 1) - (char *) &pointer->inner !=
        sizeof(struct member_address_inner))
        return 2;
    return 0;
}
