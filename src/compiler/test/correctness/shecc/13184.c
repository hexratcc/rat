// expect: 5
int *global_compound_bounded = (int[4]){5};
int main(void) {
    return global_compound_bounded[0] + global_compound_bounded[1] +
           global_compound_bounded[2] + global_compound_bounded[3];
}
