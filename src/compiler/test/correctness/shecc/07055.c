// expect: 9
typedef int outer_type;
int main(void) {
    outer_type outer = 9;
    { typedef int outer_type; outer_type inner = outer; return inner; }
}
