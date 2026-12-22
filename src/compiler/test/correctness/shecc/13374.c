// expect: 0
int global_compound_address_offset_values[3] = {17, 19, 23};
int **global_compound_address_offset_pointers =
    (int *[]){&global_compound_address_offset_values[0] + 2,
              &global_compound_address_offset_values[2] - 1};
int main(void) {
    int *forward = global_compound_address_offset_pointers[0];
    int *backward = global_compound_address_offset_pointers[1];
    return *forward != 23 || *backward != 19;
}
