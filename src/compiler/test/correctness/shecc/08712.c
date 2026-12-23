// expect: 13
struct separate_tag_namespace { int value; };
typedef int separate_tag_namespace;
int main(void) {
    typedef struct separate_tag_namespace record_alias;
    record_alias value = { 13 };
    return value.value;
}
