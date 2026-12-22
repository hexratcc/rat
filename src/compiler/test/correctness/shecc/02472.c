// expect: 2
_Bool global_true = 2;
int main(void) {
    static _Bool local_true = -3;
    return (global_true == 1) + (local_true == 1);
}
