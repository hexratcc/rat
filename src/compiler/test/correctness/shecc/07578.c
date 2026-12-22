// expect: 9
struct T;
struct T;
typedef struct T T_alias;
struct T { int a; };
struct T;
union U { int a; };
enum E { E_OUTER = 3 };
int main(void) {
    struct T;
    struct T { char c; } t;
    struct T;
    t.c = 1;
    {
        struct T { int x, y; };
        union U { char z; };
        enum E { E_INNER = 4 };
        T_alias outer;
        outer.a = 5;
        return sizeof(struct T) + sizeof(union U) + t.c + E_OUTER + E_INNER +
               outer.a - 13;
    }
}
