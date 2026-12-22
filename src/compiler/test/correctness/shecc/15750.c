// expect: 3
int main() {
    int nums[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int *first = &nums[2];
    int *second = &nums[5];
    return second - first;  /* Direct subtraction: (5-2) = 3 */
}
