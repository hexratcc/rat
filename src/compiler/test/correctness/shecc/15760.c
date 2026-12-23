// expect: 10
int main() {
    int values[20];
    int *p = values;
    int *q = values + 10;
    return q - p;  /* Direct pointer arithmetic */
}
