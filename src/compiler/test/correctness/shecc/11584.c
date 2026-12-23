// expect: 21
int main(void) {
    struct flags { unsigned int low : 3; unsigned int high : 3; }
        bits = {2, 4};
    union payload { int number; char bytes[4]; } data = {7};
    struct node { struct node *next; int value; }
        first = {0, 3}, second = {&first, 5};
    return bits.low + bits.high + data.number + first.value +
           second.value + (second.next == &first ? 0 : 1);
}
