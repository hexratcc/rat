// expect: 0
struct sized_record { int size; char *text; short bytes[2]; };
int sized_elements[] = { sizeof(int), (1 + 2), (char) 300, -(3), ~0, !(0) };
struct sized_record sized_record = {
    sizeof(struct sized_record), (char *) 0, { sizeof(short), (short) (1 << 3) }
};
struct sized_record sized_records[] = { { sizeof(char) }, { (2 + 3) } };
int sized_designated[3] = { [1] = sizeof(int) };
int main(void)
{
    enum { local_bound = 5 };
    static int local_elements[] = { sizeof(short), (local_bound + 1) };

    if (sizeof sized_elements != 6 * sizeof(int))
        return 1;
    if (sized_elements[0] != sizeof(int) || sized_elements[1] != 3 ||
        sized_elements[2] != 44 || sized_elements[3] != -3 ||
        sized_elements[4] != -1 || sized_elements[5] != 1)
        return 2;
    if (sized_record.size != sizeof(struct sized_record) || sized_record.text ||
        sized_record.bytes[0] != sizeof(short) || sized_record.bytes[1] != 8)
        return 3;
    if (sizeof sized_records != 2 * sizeof(struct sized_record) ||
        sized_records[0].size != 1 || sized_records[1].size != 5)
        return 4;
    if (sized_designated[1] != sizeof(int))
        return 5;
    if (local_elements[0] != sizeof(short) || local_elements[1] != 6)
        return 6;
    return 0;
}
