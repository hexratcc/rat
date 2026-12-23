// expect: 9
int designated_entries[4] = {[3] = 7, [1] = 2};
int main(void)
{
    return designated_entries[0] + designated_entries[1] +
           designated_entries[2] + designated_entries[3];
}
