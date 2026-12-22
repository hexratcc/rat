// expect: 7
int main(void) {
    int value = 0;
    if (value = 1)
        value = 3;
    switch (value = 4) {
    case 4: return value = 7;
    default: return 0;
    }
}
