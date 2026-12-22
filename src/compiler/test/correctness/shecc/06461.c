// expect: 7
typedef struct { int left; int right; } *anonymous_pair_pointer;
int main(void) {
    int values[4] = {1, 2, 3, 4};
    anonymous_pair_pointer pointer = (anonymous_pair_pointer)values;
    return pointer[1].left + pointer[1].right;
}
