// expect: 1050
unsigned int global_value = 1000;
int main(void)
{
    unsigned char byte = 20;
    unsigned short half = 30;
    unsigned int word = global_value;
    return byte + half + word;
}
