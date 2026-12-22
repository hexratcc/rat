// expect: 18
int main(void) {
    int later_value = 99;
    {
        extern int later_value;
        extern int later_extra, later_value;
        extern int later_function(void);
        later_value += later_extra + later_function();
        return later_value;
    }
}
int later_function(void) { return 8; }
int later_value = 10;
int later_extra = 0;
