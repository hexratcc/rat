// expect: 12
struct grouped_arrow_inner { int values[2][3]; };
struct grouped_arrow_holder { struct grouped_arrow_inner *inner; };
static struct grouped_arrow_inner grouped_arrow_inner_value;
static struct grouped_arrow_holder grouped_arrow_value = { &grouped_arrow_inner_value };
static int grouped_arrow_row_size =
    sizeof((((grouped_arrow_value.inner->values)))[1]);
int main(void) { return grouped_arrow_row_size; }
