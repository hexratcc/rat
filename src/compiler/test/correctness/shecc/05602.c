// expect: 3
typedef signed char signed_byte;
signed_byte echo_signed_byte(signed_byte value);
signed char echo_signed_byte(signed char value) { return value; }
signed_byte compatible_signed_byte_object;
signed char compatible_signed_byte_object;
int main(void) {
    signed_byte value = -1;
    return (sizeof(signed char) == 1) + (echo_signed_byte(value) == -1) +
           (compatible_signed_byte_object == 0);
}
