// expect: 44
struct pair { int left; int right; };
struct pair make_pair(int left, int right) {
    struct pair value = {left, right};
    return value;
}
int sum_pair(struct pair value) { return value.left + value.right; }
int main(void) {
    struct pair (*callback)(int, int) = make_pair;
    struct pair (*assigned)(int, int);
    struct pair indirect = callback(7, 8);
    assigned = make_pair;
    struct pair assigned_result = assigned(2, 3);
    struct pair parenthesized = (make_pair)(9, 10);
    struct pair dereferenced = (*callback)(1, 2);
    make_pair(0, 0);
    return sum_pair(make_pair(12, 13)) + indirect.left +
           parenthesized.left + dereferenced.left + assigned_result.left;
}
