// expect: 0
typedef char enum_typedef;
enum enum_typedef { ENUM_TYPEDEF = 1 };
union outer_union { int a; };
enum_typedef c;
int main(void) {
    struct shadowed { char x; };
    {
        enum shadowed { SHADOWED = 2 };
        enum shadowed s = SHADOWED;
        enum enum_typedef t = ENUM_TYPEDEF;
        if (sizeof(s) != sizeof(int) || sizeof(t) != sizeof(int))
            return 1;
    }
    {
        enum outer_union { OUTER_UNION = 3 };
        if (OUTER_UNION != 3)
            return 2;
    }
    if (sizeof(struct shadowed) != 1)
        return 3;
    return sizeof(enum_typedef) + sizeof(c) - 2;
}
