// expect: 13
int third(int values[static 3]) { return values[2]; }
int sum_pair(int values[restrict static 2]) { return values[0] + values[1]; }
int main(void) {
    int values[3] = { 3, 4, 6 };
    return third(values) + sum_pair(values);
}
