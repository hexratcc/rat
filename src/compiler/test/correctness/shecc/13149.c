// expect: 9
struct global_compound_pair { int first; int second; };
struct global_compound_pair global_compound_value =
    (struct global_compound_pair){.second = 6, .first = 3};
int main(void) {
    return global_compound_value.first + global_compound_value.second;
}
