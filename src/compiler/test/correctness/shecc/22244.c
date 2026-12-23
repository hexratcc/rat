// expect: 12
struct grouped_global_holder { int values[2][3]; };
static struct grouped_global_holder grouped_global_value;
static int grouped_global_row_size =
    sizeof((((grouped_global_value.values)))[1]);
int main(void) { return grouped_global_row_size; }
