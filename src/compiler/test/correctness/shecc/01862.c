// expect: 0
typedef int (*float_callback_type)(double);
int global_float_callback_type_size = sizeof(float_callback_type);
int main(void) {
    return sizeof(float_callback_type) != sizeof(int *) ||
           global_float_callback_type_size != sizeof(int *);
}
