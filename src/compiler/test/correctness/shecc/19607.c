// expect: 25
int global_values[] = {3, 5, 8};
struct global_offset_record { int values[3]; };
static struct global_offset_record global_offset = {{1, 2, 8}};
enum global_offsets {
    global_offset_count = 1 + 1,
    global_offset_shift = global_offset_count << 1
} global_marker = global_offset_shift;
static enum global_offsets global_half = global_offset_count;
int *global_last = &global_values[0] + global_offset_count;
int *global_first = &global_values[2] - (1 + 1);
int *member_last = &global_offset.values[0] + (global_offset_shift / 2);
int main(void) {
    return *global_last + *global_first + *member_last + global_marker +
           global_half;
}
