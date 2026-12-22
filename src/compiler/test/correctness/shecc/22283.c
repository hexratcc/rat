// expect: 20
struct nested { int values[2]; };
struct holder { int values[3]; struct nested nested; };
int main(void) {
    struct holder value;
    return sizeof(value.values) + sizeof(value.nested.values);
}
