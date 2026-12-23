// expect: 5
typedef short global_sizeof_short;
static int global_sizeof_cast_source;
static int global_sizeof_casts = sizeof((char)global_sizeof_cast_source) +
                                 sizeof((global_sizeof_short)global_sizeof_cast_source) +
                                 sizeof((unsigned short)global_sizeof_cast_source);
int main(void) { return global_sizeof_casts; }
