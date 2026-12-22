// expect: 9
struct local_pair { int first; int second; };
int values(void)
{
    static struct local_pair pair = {4, 5};
    return pair.first + pair.second;
}
int main(void)
{
    return values();
}
