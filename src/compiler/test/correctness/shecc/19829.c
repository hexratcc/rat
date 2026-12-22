// expect: 31
struct inner { int pad; int values[3]; };
struct outer { int tag; struct inner nested[2]; };
enum { SECOND = 1 };
static struct outer record = {7, {{1, {2, 3, 4}}, {5, {6, 7, 8}}}};
struct slots { int *first; int *second; int *third; };
static struct slots table = {&record.tag, &record.nested[SECOND].values[1 + 1],
                             &record.nested[0].values[0] + 2};
int main(void) {
    static int *local[2] = {&record.nested[SECOND].pad,
                            &record.nested[1].values[0] + 1};
    return *table.first + *table.second + *table.third + *local[0] + *local[1];
}
