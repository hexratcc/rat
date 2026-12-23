// expect: 4
int main() {
    int values[3];
    values[1] = 2;
    values[2] = 3;
    return sizeof(values[1] + values[2]);
}
