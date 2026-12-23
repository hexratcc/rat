// expect: 1
int main(void)
{
    return sizeof(__DATE__) == 12 && sizeof(__TIME__) == 9;
}
