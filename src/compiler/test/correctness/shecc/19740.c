// expect: 0
struct pointer_member_inner { int field; };
struct pointer_member_outer { struct pointer_member_inner *member; };
typedef int (*pointer_member_callback)(int);
struct pointer_member_callback_holder { pointer_member_callback callback; };
int add_one(int value) { return value + 1; }
int main(void) {
    struct pointer_member_inner inner = {55};
    struct pointer_member_outer outer = {&inner};
    struct pointer_member_outer *outer_pointer = &outer;
    struct pointer_member_callback_holder callback_holder = {add_one};
    return (*outer.member).field != 55 ||
           (*outer_pointer->member).field != 55 ||
           (*callback_holder.callback)(41) != 42;
}
