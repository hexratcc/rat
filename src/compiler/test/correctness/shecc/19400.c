// expect: 10
struct local_pair { int first; int second; };
int values(void)
{
    static struct local_pair left = {1, 2}, right = {3, 4};
    return left.first + left.second + right.first + right.second;
}
int main(void)
{
    return values();
}
