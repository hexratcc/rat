// expect: 18
union flags {
    unsigned int : 2;
    unsigned int value : 3;
    unsigned int raw;
};
static union flags first = {5}, second = {6};
int main(void) {
    union flags local = {7};
    return first.value + second.value + local.value;
}
