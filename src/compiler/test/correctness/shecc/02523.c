// expect: 0
_Bool odd(int v) { return v & 1; }
_Bool call(_Bool (*m)(int), int v) { if (m(v)) return 1; return 0; }
_Bool (*global_ptr)(int) = odd;
int main(void)
{
    _Bool (*local_ptr)(int) = odd;
    _Bool (*assigned)(int);
    assigned = odd;
    return !call(odd, 3) | !call(local_ptr, 5) << 1 | !assigned(7) << 2 |
           !global_ptr(9) << 3 | call(odd, 2) << 4;
}
