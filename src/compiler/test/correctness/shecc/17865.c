// expect: 8
typedef struct { int values[2]; } pd_typedef_record;
typedef pd_typedef_record *pd_typedef_pointer;
static pd_typedef_pointer pd_typedef_value;
static int pd_typedef_size = sizeof((*pd_typedef_value).values);
int main(void) { return pd_typedef_size; }
