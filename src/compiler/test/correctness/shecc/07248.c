// expect: 11
typedef int shadowed_type;
int main(void) {
    { typedef int shadowed_type; shadowed_type value = 11; return value; }
}
