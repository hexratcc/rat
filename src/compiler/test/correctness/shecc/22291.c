// expect: 8
int main(void)
{
    static char buffer[8] = "hi";
    return sizeof(buffer);
}
