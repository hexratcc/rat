// expect: 9
int *global_compound_array = (int[]){2, 3, 4};
int main(void) {
    return global_compound_array[0] + global_compound_array[1] +
           global_compound_array[2];
}
