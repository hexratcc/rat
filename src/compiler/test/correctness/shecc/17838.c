// expect: 4
enum grouped_size_enum { grouped_size_value };
static int grouped_enumerator_size = sizeof((grouped_size_value));
int main(void) { return grouped_enumerator_size; }
