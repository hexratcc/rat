// expect: 100
typedef int *int_ptr;
int main() {
    int values[3] = {42, 100, 200};
    int_ptr p = values;
    return p[1];  /* Array indexing - NOW WORKING with fix */
}
