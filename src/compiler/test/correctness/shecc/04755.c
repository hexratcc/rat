// expect: 2
int main(void) {
    unsigned int all = 0xffffffffU;
    return (all == 0xffffffffU) + (all > 1U);
}
