// expect: 8
struct psize_record { int values[2]; };
static struct psize_record psize_object;
static int psize_member_array = sizeof(psize_object.values);
int main(void) { return psize_member_array; }
