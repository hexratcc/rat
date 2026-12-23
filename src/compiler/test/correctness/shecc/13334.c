// expect: 0
int global_compound_address_value = 12;
int **global_compound_address_values =
    (int *[]){&global_compound_address_value};
int main(void) { return **global_compound_address_values != 12; }
