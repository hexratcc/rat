// expect: 3
int main(void) {
    struct local_loop_record { int value; };
    union local_loop_union { int value; char byte; };
    int count = 0;
    for (struct local_loop_record item; count < 3; count++) item.value = count;
    count = 0;
    for (union local_loop_union item; count < 3; count++) item.value = count;
    return count;
}
