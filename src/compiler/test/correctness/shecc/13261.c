// expect: 1
int **global_compound_pointer_array = (int *[]){0, 0};
int main(void) {
    return global_compound_pointer_array[0] == 0 &&
           global_compound_pointer_array[1] == 0;
}
