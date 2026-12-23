// expect: 11
typedef struct { _Bool a, b, c, d, e, f; } flags_t;
int count(const flags_t *spec) {
    flags_t copy;
    copy = *spec;
    return copy.a + copy.b * 2 + copy.f * 4;
}
int main(void) {
    flags_t flags = {1, 0, 0, 0, 0, 1};
    flags_t again = flags;
    return count(&flags) + count(&again) + (sizeof(flags_t) == 6);
}
