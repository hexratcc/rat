// expect: 15
typedef struct { int values[3]; } holder_t;
typedef holder_t holder_alias;
typedef holder_alias *holder_ptr;
int main(void) {
    holder_alias value = {{1, 2, 3}};
    holder_ptr pointer = &value;
    return pointer->values[2] + sizeof(pointer->values);
}
