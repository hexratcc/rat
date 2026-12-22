// expect: 0
struct pointer_member_holder { int *value; };
typedef char *pointer_member_char_ptr;
struct pointer_member_indirect_holder {
    pointer_member_char_ptr character;
    int **value;
};
int main(void) {
    int direct = 29;
    int *direct_pointer = &direct;
    char character = 'x';
    struct pointer_member_holder holder = {&direct};
    struct pointer_member_holder *pointer = &holder;
    struct pointer_member_indirect_holder indirect = {&character,
                                                       &direct_pointer};
    struct pointer_member_indirect_holder *indirect_pointer = &indirect;
    return *holder.value != 29 || *pointer->value != 29 ||
           *indirect.character != 'x' || **indirect.value != 29 ||
           **indirect_pointer->value != 29;
}
