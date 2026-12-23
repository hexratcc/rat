// expect: 0
int main(void)
{
    int dirty = 0;
    for (int pass = 0; pass < 2; pass++) {
        char text[12] = "ab";
        for (int i = 2; i < 12; i++) {
            if (text[i] != 0)
                dirty++;
            text[i] = 'Q';
        }
    }
    return dirty;
}
