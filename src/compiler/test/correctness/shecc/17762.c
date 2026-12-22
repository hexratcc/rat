// expect: 0
int grouped_shift = (-8 >> 1) + 12;
int grouped_product = (1 + 2) * (3 + 4);
int grouped_negation = -(1 + 2);
int grouped_logic = !(1 - 1) + ~(0);
static int grouped_nested = ((-8) >> 1) * (2 - (3 - 2));
int main(void)
{
    if (grouped_shift != 8)
        return 1;
    if (grouped_product != 21)
        return 2;
    if (grouped_negation != -3)
        return 3;
    if (grouped_logic != 0)
        return 4;
    if (grouped_nested != -4)
        return 5;
    return 0;
}
