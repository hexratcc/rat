// expect: 9
struct nested_inner { char pad; int value; };
struct nested_outer { int prefix; struct nested_inner inner; };
static struct nested_outer global_nested = {2, {1, 9}};
int *nested_value = &global_nested.inner.value;
int main(void) { return *nested_value; }
