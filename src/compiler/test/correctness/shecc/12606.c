// expect: 66
struct mixed { int value; char tag; };
int main(void) {
    struct mixed first = {65, 1};
    struct mixed second;
    second = first;
    return second.value + second.tag;
}
