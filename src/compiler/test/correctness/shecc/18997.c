// expect: 19
const static int file_value = 4;
static int next_value(void)
{
    static int counter = 7;
    const static int bias = 0;
    return counter++ + bias;
}
int main(void)
{
    return file_value + next_value() + next_value();
}
