// expect: 12
struct redeclared_record;
struct redeclared_record;
struct redeclared_record { int value; };
struct redeclared_record;
union redeclared_union { int value; };
union redeclared_union;
union redeclared_union;
int main(void)
{
    struct redeclared_record record;
    union redeclared_union alias;
    record.value = 5;
    alias.value = 7;
    return record.value + alias.value;
}
