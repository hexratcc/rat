// expect: 60
struct gp_size_record { int values[2][3]; };
static struct gp_size_record *gp_size_pointer;
static int gp_size = sizeof gp_size_pointer->values[1] +
                     sizeof(gp_size_pointer->values) +
                     sizeof((gp_size_pointer->values)[1]) +
                     sizeof *&gp_size_pointer->values[1];
int main(void) { return gp_size; }
