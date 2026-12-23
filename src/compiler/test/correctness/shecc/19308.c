// expect: 7
struct byte_designated_values { char first; char second; int third; };
struct byte_designated_values byte_values = {.third = 5, .second = 2};
int main(void)
{
    return byte_values.first + byte_values.second + byte_values.third;
}
