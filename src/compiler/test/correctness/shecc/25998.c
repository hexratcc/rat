// expect: 0
void *memcpy(void *dest, const void *src, int count);
struct pair {
    int a, b;
};
int main(void)
{
    struct pair x = {3, 4}, y;
    int src[2] = {5, 6}, dst[2];
    void *(*copy)(void *, const void *, int) = memcpy;
    if (memcpy(&y, &x, sizeof(x)) != &y || y.b != 4)
        return 1;
    if (copy(dst, src, sizeof(src)) != dst || dst[1] != 6)
        return 2;
    return 0;
}
