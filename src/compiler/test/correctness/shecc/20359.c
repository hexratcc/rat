// expect: 0
int inc(int x) { return x + 1; }
int (*f)(int) = inc;
int (**s)(int) = &f;
int (** const *t)(int) = &s;
int main(void)
{
    int (** const cs)(int) = &f;
    int (*** const ct)(int) = &s;
    return (**t)(1) != 2 || (*cs)(2) != 3 || (**ct)(3) != 4;
}
