// expect: 1
int writable_static_string(void)
{
    static char buffer[8] = "hi";
    buffer[0] = 'H';
    return buffer[0] == 'H' && buffer[1] == 'i' && buffer[2] == 0;
}
int main(void) { return writable_static_string(); }
