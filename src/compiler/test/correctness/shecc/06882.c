// expect: 2
struct pair { int first; int second; };
int main(void) {
    struct pair value;
    struct pair *present = &value;
    struct pair *absent = 0;
    return (!present == 0) + (!absent == 1);
}
