// expect: 0
struct value { int member; };
int main(void) {
    int values[1] = {};
    struct value item = {};
    int value = (int){};
    int *pointer = (int*){};
    return values[0] || item.member || value || pointer != 0;
}
