// expect: 22
int y = 2;
int twice(int);
int main(void) {
    y = 3;
    int y = 4;
    {
        extern int y;
        extern int y;
        if (y != 3)
            return 1;
    }
    extern int twice(int);
    int twice(int), twice(int);
    for (int i = 0; i < 1; i++) {
        int i = 9;
        if (i != 9)
            return 2;
    }
    {
        int y = 5;
        if (y != 5)
            return 3;
    }
    switch (y) {
        int y;
    case 4:
        y = 7;
        return twice(y) + 8 + (y - 7);
    }
    return 0;
}
int twice(int a) { return a * 2; }
