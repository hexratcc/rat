// expect: 12
static int global_dereferenced_size_object[2];
static int global_dereferenced_size =
    sizeof *&global_dereferenced_size_object +
    sizeof(*&global_dereferenced_size_object[1]);
int main(void) { return global_dereferenced_size; }
