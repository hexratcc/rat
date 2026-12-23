// expect: 4
struct a_record_tag_name_longer_than_thirty_two_bytes { int value; };
int main(void) {
    struct a_record_tag_name_longer_than_thirty_two_bytes item = {4};
    return item.value;
}
