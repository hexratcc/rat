// expect: 0
int discarded_logical_operand;
unsigned long long discarded_logical_value =
    0 && discarded_logical_operand ? 0x100000000ULL : 1U;
int main(void) { return discarded_logical_value != 1U; }
