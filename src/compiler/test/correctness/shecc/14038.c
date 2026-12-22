// expect: 3
struct loop_record { int value; };
union loop_union { int value; char byte; };
int main(void) {
    int count = 0;
    for (struct loop_record item; count < 3; count++) item.value = count;
    count = 0;
    for (union loop_union item; count < 3; count++) item.value = count;
    return count;
}
