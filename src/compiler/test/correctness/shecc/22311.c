// expect: 4
struct sizeof_singleton_static_inner { int values[1]; };
struct sizeof_singleton_static_holder {
    struct sizeof_singleton_static_inner rows[2][1];
};
static struct sizeof_singleton_static_holder value;
static int size = sizeof value.rows[0][0].values;
int main(void) { return size; }
