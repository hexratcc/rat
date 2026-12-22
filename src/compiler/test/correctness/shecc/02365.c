// expect: 10
struct holder { char text[6]; int tag; };
struct holder global_member = { "a\0" "bc", 7 };
char global_array[] = "a\0bc";
int main(void) {
    struct holder local_member = { "a\0bc", 9 };
    char local_array[6] = "x\0" "yz";
    char *pointer = "p\0q";
    return (global_member.text[2] == 'b') + (global_member.text[3] == 'c') +
           (global_member.tag == 7) + (sizeof(global_array) == 5) +
           (global_array[3] == 'c') + (local_member.text[3] == 'c') +
           (local_member.tag == 9) + (local_array[2] == 'y') +
           (local_array[3] == 'z') + (pointer[2] == 'q');
}
