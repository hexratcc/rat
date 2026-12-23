// expect: 1
int zeroed_entry(void)
{
    static int entries[2];
    entries[1]++;
    return entries[0] == 0;
}
int main(void) { return zeroed_entry(); }
