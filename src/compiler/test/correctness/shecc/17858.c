// expect: 36
struct pd_size_record { int values[2][3]; };
static struct pd_size_record *pd_size_pointer;
static int pd_size = sizeof((*pd_size_pointer).values) +
                     sizeof((*pd_size_pointer).values[1]);
int main(void) { return pd_size; }
