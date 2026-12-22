// expect: 8
int hidden_function(void) { return 8; }
int main(void) {
    int hidden_function = 0;
    {
        extern int hidden_function(void);
        return hidden_function();
    }
}
