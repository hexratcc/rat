// expect: 0
struct abstract_array_pair { int first; int second; };
int global_abstract_record_array_size =
    sizeof(struct abstract_array_pair[2]);
int main(void) {
    return global_abstract_record_array_size !=
           4 * sizeof(int);
}
