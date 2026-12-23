// expect: 3
enum complete_later { later_a, later_b };
enum complete_later file_value = later_b;
int main(void) {
    enum complete_later local = later_b;
    enum complete_later *p = &local;
    return file_value + *p + (sizeof(enum complete_later) == sizeof(int));
}
