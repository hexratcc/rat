// expect: 12
struct grouped_nested_inner { int values[2][3]; };
struct grouped_nested_holder { struct grouped_nested_inner inner; };
static struct grouped_nested_holder grouped_nested_value;
static int grouped_nested_row_size =
    sizeof((((grouped_nested_value.inner.values)))[1]);
int main(void) { return grouped_nested_row_size; }
