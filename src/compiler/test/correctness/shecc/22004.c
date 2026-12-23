// expect: 0
int sizeof_walk_callee(int value) { return value; }
int main(void)
{
    int (*callback)(int) = sizeof_walk_callee;
    int (*callbacks[3])(int);

    if (sizeof callback != sizeof(int (*)(int))) return 1;
    if (sizeof(&sizeof_walk_callee) != sizeof(int (*)(int))) return 2;
    if (sizeof &*callback != sizeof(int (*)(int))) return 3;
    if (sizeof callbacks[1] != sizeof(int (*)(int))) return 4;
    return 0;
}
