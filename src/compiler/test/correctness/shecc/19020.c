// expect: 5
int static_address_constants(void)
{
    static int values[3] = {1, 2, 3};
    static int *decayed = values;
    static int *addressed = &values[0];
    return decayed[1] + addressed[2];
}
int main(void) { return static_address_constants(); }
