// expect: 7
int main(void) {
    int values[2] = { 4, 7 };
    int *pointer = values;
    return ("cat")[1] + (pointer)[1] - 'a';
}
