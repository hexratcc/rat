// expect: 0
enum { brace_constant = 3 };
int brace_before = 7;
int brace_array[] = {1 ? 2 : 3, 4};
int brace_logical[3] = {0 ? 5 : 6, 1 && 2, 0 || brace_constant};
int brace_operands[] = {sizeof(int) == 4 ? 8 : 9, -1 ? 10 : 11,
                        'a' ? 12 : 13, brace_constant ? 14 : 15};
int brace_nested[2][2] = {{1 ? 16 : 17, 18}, {0 ? 19 : 20, 21 && 0}};
struct brace_pair { int x, y; } brace_record = {1 ? 22 : 23, 0 && 1};
struct brace_pair brace_records[] = {{1 ? 24 : 25, 26}, {27, 0 ? 28 : 29}};
long long brace_wide[] = {1 ? 0x100000000LL : 0, 0 || -1};
int brace_after = 30;
int main(void) {
    static int brace_static[] = {1 ? 31 : 32, 1 && 1};
    return (brace_before != 7) + (brace_array[0] != 2) +
           (brace_array[1] != 4) + (sizeof(brace_array) != 2 * sizeof(int)) +
           (brace_logical[0] != 6) + (brace_logical[1] != 1) +
           (brace_logical[2] != 1) + (brace_operands[0] != 8) +
           (brace_operands[1] != 10) + (brace_operands[2] != 12) +
           (brace_operands[3] != 14) + (brace_nested[0][0] != 16) +
           (brace_nested[0][1] != 18) + (brace_nested[1][0] != 20) +
           (brace_nested[1][1] != 0) + (brace_record.x != 22) +
           (brace_record.y != 0) + (brace_records[0].x != 24) +
           (brace_records[1].y != 29) + (brace_wide[0] != 0x100000000LL) +
           (brace_wide[1] != 1) + (brace_after != 30) +
           (brace_static[0] != 31) + (brace_static[1] != 1);
}
