// expect: 0
int main(void) {
    signed char value = 0;
    void *bridge = &value;
    signed char *round_trip = bridge;
    return *round_trip;
}
