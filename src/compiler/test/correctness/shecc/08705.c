// expect: 6
enum block_enum_tag { block_enum_value = 6 };
int main(void) {
    enum block_enum_tag value = block_enum_value;
    return value;
}
