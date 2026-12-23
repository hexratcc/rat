// expect: 0
int global_compound_address_elements[2] = {10, 13};
int **global_compound_address_element_values =
    (int *[]){&global_compound_address_elements[1]};
int main(void) {
    int *element = global_compound_address_element_values[0];
    return *element != 13;
}
