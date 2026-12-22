// expect: 7
struct designated_values { int first; int second; int third; };
struct designated_values values = {.third = 5, .second = 2};
int main(void)
{
    return values.first + values.second + values.third;
}
