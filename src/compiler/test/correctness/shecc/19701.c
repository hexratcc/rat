// expect: 0
int global_wide_offset_values[] = {17, 23};
int *global_wide_offset =
    &global_wide_offset_values[0] + (0x100000000ULL >> 32);
int *global_wide_decay_offset =
    global_wide_offset_values + (0x100000000ULL >> 32);
int *global_wide_negative_offset =
    &global_wide_offset_values[1] - (0x100000000ULL >> 32);
struct global_wide_offset_holder { int *value; };
struct global_wide_offset_holder global_wide_offset_aggregate = {
    &global_wide_offset_values[0] + (0x100000000ULL >> 32)};
int main(void) {
    int *aggregate_value = global_wide_offset_aggregate.value;
    return *global_wide_offset != 23 || *global_wide_decay_offset != 23 ||
           *global_wide_negative_offset != 17 ||
           *aggregate_value != 23;
}
