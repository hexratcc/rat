// expect: 0
int global_function_pointer_size = sizeof(int (*)(void));
int global_typed_function_pointer_size = sizeof(int (*)(int, const char *));
int global_unprototyped_function_pointer_size = sizeof(int (*)());
int global_variadic_function_pointer_size = sizeof(int (*)(int, ...));
int global_float_function_pointer_size =
    sizeof(int (*)(float, double, long double));
int global_nested_function_pointer_size = sizeof(int (*(*)(int))[2]);
int global_returned_function_pointer_size = sizeof(int (*(*)(int))(int));
int global_deep_returned_function_pointer_size =
    sizeof(int (*(*(*)(int))(int))(int));
int global_mixed_returned_function_pointer_size =
    sizeof(int (*(*(*)(int))[2])(int));
int global_pointer_to_callback_array_size = sizeof(int (*(*)[2])(int));
int global_callback_array_returning_callback_size =
    sizeof(int (*(*[2])(int))(int));
int global_matrix_of_callbacks_size = sizeof(int (*[2][3])(int));
int global_matrix_of_callbacks_returning_callbacks_size =
    sizeof(int (*(*[2][3])(int))(int));
int global_callback_array_returning_array_size =
    sizeof(int (*(*[2])(int))[3]);
int global_array_of_callback_array_pointers_size =
    sizeof(int (*(*[2])[3])(int));
int global_matrix_of_callback_array_pointers_size =
    sizeof(int (*(*[2][3])[4])(int));
int main(void) {
    return sizeof(int (*)(void)) != sizeof(int *) ||
           global_function_pointer_size != sizeof(int *) ||
           sizeof(int (*)(int, const char *)) != sizeof(int *) ||
           global_typed_function_pointer_size != sizeof(int *) ||
           sizeof(int (*)()) != sizeof(int *) ||
           global_unprototyped_function_pointer_size != sizeof(int *) ||
           sizeof(int (*)(int, ...)) != sizeof(int *) ||
           global_variadic_function_pointer_size != sizeof(int *) ||
           sizeof(int (*)(float, double, long double)) != sizeof(int *) ||
           global_float_function_pointer_size != sizeof(int *) ||
           sizeof(int (*(*)(int))[2]) != sizeof(int *) ||
           global_nested_function_pointer_size != sizeof(int *) ||
           sizeof(int (*(*)(int))(int)) != sizeof(int *) ||
           global_returned_function_pointer_size != sizeof(int *) ||
           sizeof(int (*(*(*)(int))(int))(int)) != sizeof(int *) ||
           global_deep_returned_function_pointer_size != sizeof(int *) ||
           sizeof(int (*(*(*)(int))[2])(int)) != sizeof(int *) ||
           global_mixed_returned_function_pointer_size != sizeof(int *) ||
           sizeof(int (*(*)[2])(int)) != sizeof(int *) ||
           global_pointer_to_callback_array_size != sizeof(int *) ||
           sizeof(int (*(*[2])(int))(int)) != 2 * sizeof(int *) ||
           global_callback_array_returning_callback_size != 2 * sizeof(int *) ||
           sizeof(int (*[2][3])(int)) != 6 * sizeof(int *) ||
           global_matrix_of_callbacks_size != 6 * sizeof(int *) ||
           sizeof(int (*(*[2][3])(int))(int)) != 6 * sizeof(int *) ||
           global_matrix_of_callbacks_returning_callbacks_size !=
               6 * sizeof(int *) ||
           sizeof(int (*(*[2])(int))[3]) != 2 * sizeof(int *) ||
           global_callback_array_returning_array_size != 2 * sizeof(int *) ||
           sizeof(int (*(*[2])[3])(int)) != 2 * sizeof(int *) ||
           global_array_of_callback_array_pointers_size !=
               2 * sizeof(int *) ||
           sizeof(int (*(*[2][3])[4])(int)) != 6 * sizeof(int *) ||
           global_matrix_of_callback_array_pointers_size !=
               6 * sizeof(int *);
}
