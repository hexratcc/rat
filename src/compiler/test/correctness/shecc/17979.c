// expect: 8
struct psize_inner { int values[2]; };
struct psize_outer { struct psize_inner inner; };
static struct psize_outer psize_nested_object;
static int psize_nested_member_array = sizeof(psize_nested_object.inner.values);
int main(void) { return psize_nested_member_array; }
