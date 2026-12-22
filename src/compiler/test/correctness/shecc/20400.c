// expect: 0
typedef int (**slot_t)(int);
typedef int (*callback_t)(int);
int inc(int x) { return x + 1; }
int (*cb)(int) = inc;
slot_t get(void) { return &cb; }
slot_t *get_deeper(void) { static slot_t s = &cb; return &s; }
callback_t *get_typedef(void) { return &cb; }
int main(void)
{
    typedef int (**local_slot_t)(int);
    local_slot_t (*pg)(void) = get;
    slot_t s = get();
    slot_t *ss = get_deeper();
    callback_t *ts = get_typedef();
    local_slot_t ls = pg();
    return (*get())(2) != 3 || (*s)(1) != 2 || (**get_deeper())(3) != 4 ||
           (**ss)(4) != 5 || (*pg())(5) != 6 || (*ls)(6) != 7 ||
           (*get_typedef())(7) != 8 || (*ts)(8) != 9;
}
