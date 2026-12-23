// expect: 9
union block_union { int value; char byte; };
int main(void) {
    typedef union block_union union_alias;
    union_alias value;
    value.value = 9;
    return value.value;
}
