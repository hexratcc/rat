// expect: 7
struct typedef_pair { int left; int right; };
typedef struct typedef_pair *pair_pointer;
int main(void) {
    struct typedef_pair value = {3, 4};
    pair_pointer pointer = &value;
    return pointer[0].left + pointer[0].right;
}
