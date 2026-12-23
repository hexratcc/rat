// expect: 1
typedef int *int_pointer;
int main(void) {
    int values[2];
    int_pointer typed = &values[1];
    int *spelled = &values[0];
    return typed - spelled;
}
