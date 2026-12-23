// expect: 20
typedef int *int_ptr;
int main() {
    int values[3] = {10, 20, 30};
    int_ptr p = &values[2];
    --p;
    return *p;
}
