// expect: 14
struct loop_record { int value; };
int main(void) {
    for (typedef struct loop_record loop_alias; 1; ) {
        loop_alias value = { 14 };
        return value.value;
    }
}
