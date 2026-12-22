// expect: 3
int main(void)
{
    int count = 0;
    for (unsigned int value = 0xfffffffeU; value != 1U; value++)
        count++;
    return count;
}
