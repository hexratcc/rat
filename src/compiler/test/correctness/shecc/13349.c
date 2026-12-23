// expect: 0
int global_compound_pointer_decay_values[2] = {3, 5};
int *global_compound_pointer_decay_rows[1] =
    {global_compound_pointer_decay_values};
int ***global_compound_pointer_decay =
    (int **[]){global_compound_pointer_decay_rows};
int ***global_compound_pointer_address =
    (int **[]){&global_compound_pointer_decay_rows[0]};
int main(void) {
    int **row = global_compound_pointer_decay[0];
    int **addressed_row = global_compound_pointer_address[0];
    int *element = row[0];
    int *addressed_element = addressed_row[0];
    return element[1] != 5 || addressed_element[1] != 5;
}
