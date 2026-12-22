// expect: 4
struct gd_member_record { int values[2]; };
static struct gd_member_record gd_member;
static int gd_member_size = sizeof *&gd_member.values[1];
int main(void) { return gd_member_size; }
