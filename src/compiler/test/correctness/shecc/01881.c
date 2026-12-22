// expect: 0
int global_float_type_size = sizeof(float) + sizeof(double) +
                             sizeof(long double);
typedef double global_sizeof_real;
int global_typedef_float_array_size = sizeof(global_sizeof_real[2]);
int global_float_array_size = sizeof(float[2][3]);
int global_double_pointer_size = sizeof(double (*)[2]);
int main(void) {
    return global_float_type_size != 4 + 8 + (sizeof(void *) == 8 ? 16 : 8) ||
           global_float_array_size != 6 * sizeof(float) ||
           global_typedef_float_array_size != 2 * sizeof(double) ||
           global_double_pointer_size != sizeof(double *);
}
