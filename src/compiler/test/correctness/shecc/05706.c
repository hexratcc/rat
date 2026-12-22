// expect: 1
typedef unsigned char *uchar_pointer;
typedef uchar_pointer *uchar_pointer_pointer;
typedef uchar_pointer_pointer *uchar_pointer_pointer_pointer;
int main(void) {
    unsigned char bytes[1] = {255};
    uchar_pointer pointer = bytes;
    uchar_pointer_pointer pointer_to_pointer = &pointer;
    uchar_pointer_pointer_pointer pointer_to_pointer_to_pointer =
        &pointer_to_pointer;
    uchar_pointer_pointer loaded_pointer_to_pointer =
        *pointer_to_pointer_to_pointer;
    uchar_pointer loaded_pointer = *loaded_pointer_to_pointer;
    return loaded_pointer[0] / 2 == 127;
}
