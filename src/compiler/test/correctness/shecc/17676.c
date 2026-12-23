// expect: 0
int pointer_cast_objects[4];
int *pointer_cast_null = (int *) 0;
void *pointer_cast_void = (void *) 0;
char *pointer_cast_chain = (char *) (void *) (1 - 1);
char *pointer_cast_string = (char *) "abc";
char *pointer_cast_bytes = (char *) pointer_cast_objects + 1;
int *pointer_cast_element = (int *) &pointer_cast_objects[1];
int *pointer_cast_outer = (int *) (char *) pointer_cast_objects + 1;
int *pointer_cast_integer = (int *) 0 + 2;
struct pointer_cast_record { char *text; int *element; };
struct pointer_cast_record pointer_cast_record = {
    (char *) "xy", (int *) &pointer_cast_objects[0] + 3
};
int main(void)
{
    char *base = (char *) pointer_cast_objects;
    char *null = (char *) 0;

    if (pointer_cast_null || pointer_cast_void || pointer_cast_chain)
        return 1;
    if (pointer_cast_string[1] != 'b')
        return 2;
    if (pointer_cast_bytes - base != 1)
        return 3;
    if (pointer_cast_element != &pointer_cast_objects[1])
        return 4;
    if (pointer_cast_outer != &pointer_cast_objects[1])
        return 5;
    if ((char *) pointer_cast_integer - null != 2 * sizeof(int))
        return 6;
    if (pointer_cast_record.text[1] != 'y' ||
        pointer_cast_record.element != &pointer_cast_objects[3])
        return 7;
    return 0;
}
