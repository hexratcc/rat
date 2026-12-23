// expect: 8
unsigned long long logical_and_true =
    0x100000000ULL && 1 ? 0x100000000ULL : 1U;
unsigned long long logical_and_false =
    0 && 0x100000000ULL ? 0x100000000ULL : 1U;
unsigned long long logical_or_true =
    0 || 0x100000000ULL ? 0x100000000ULL : 1U;
unsigned long long logical_or_false =
    0 || 0 ? 0x100000000ULL : 1U;
unsigned long long logical_precedence =
    1 || 0 && 0 ? 0x100000000ULL : 1U;
unsigned long long logical_grouped_precedence =
    (1 || 0) && 0 ? 0x100000000ULL : 1U;
unsigned long long logical_unary_not =
    !0 && 0x100000000ULL ? 0x100000000ULL : 1U;
unsigned long long logical_nested =
    0 ? 1U : 1 && 0x100000000ULL ? 0x100000000ULL : 1U;
int main(void) {
    return (logical_and_true == 0x100000000ULL) +
           (logical_and_false == 1ULL) +
           (logical_or_true == 0x100000000ULL) +
           (logical_or_false == 1ULL) +
           (logical_precedence == 0x100000000ULL) +
           (logical_grouped_precedence == 1ULL) +
           (logical_unary_not == 0x100000000ULL) +
           (logical_nested == 0x100000000ULL);
}
