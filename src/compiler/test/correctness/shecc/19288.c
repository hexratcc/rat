// expect: 17
struct static_pair { int first; int second; };
static struct static_pair global_pair = {8, 9};
int main(void)
{
    return global_pair.first + global_pair.second;
}
