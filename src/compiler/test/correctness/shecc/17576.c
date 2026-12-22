// expect: 8
struct global_sizeof_compound_record { char tag; int value; };
static int global_sizeof_record_compound =
    sizeof((struct global_sizeof_compound_record){0, 0});
int main(void) { return global_sizeof_record_compound; }
