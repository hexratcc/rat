// expect: 12
int main(void) {
    for (extern int for_function(void); 1; )
        return for_function();
}
int for_function(void) { return 12; }
