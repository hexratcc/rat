// expect: 0
struct walk_record { int value; char tag; int values[5]; };
int main(void)
{
    struct walk_record object, *pointer = &object, records[3];
    int values[4], *cursor = values, matrix[2][3], *slots[7], (*row)[6] = 0;
    char byte;

    if (sizeof &object.value != sizeof(int *)) return 1;
    if (sizeof(&pointer->tag) != sizeof(char *)) return 2;
    if (sizeof &records[1].value != sizeof(int *)) return 3;
    if (sizeof *&values[1] != sizeof(int)) return 4;
    if (sizeof(&*cursor) != sizeof(int *)) return 5;
    if (sizeof *&byte != 1) return 6;
    if (sizeof(*&object) != sizeof(struct walk_record)) return 7;
    if (sizeof (&object)->tag != 1) return 8;
    if (sizeof records->values != 5 * sizeof(int)) return 9;
    if (sizeof records[2].tag != 1) return 10;
    if (sizeof *slots != sizeof(int *)) return 11;
    if (sizeof *matrix != 3 * sizeof(int)) return 12;
    if (sizeof row[0] != 6 * sizeof(int)) return 13;
    if (sizeof (*row)[1] != sizeof(int)) return 14;
    if (sizeof &(*row)[1] != sizeof(int *)) return 15;
    if (sizeof(*(char *) cursor) != 1) return 16;
    if (sizeof((struct walk_record *) 0)->values != 5 * sizeof(int)) return 17;
    if (sizeof(&*matrix) != sizeof(int *)) return 18;
    if (sizeof((char) object.value) != 1) return 19;
    if (sizeof(*&pointer->values) != 5 * sizeof(int)) return 20;
    return 0;
}
