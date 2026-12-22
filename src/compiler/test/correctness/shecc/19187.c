// expect: 1
struct zeroed_pair { int first; int second; };
int zeroed_record(void)
{
    static struct zeroed_pair pair;
    pair.second = 1;
    return pair.first == 0;
}
int main(void) { return zeroed_record(); }
