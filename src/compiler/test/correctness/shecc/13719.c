// expect: 0
struct P { int x, y; };
typedef struct P PT;
int *gp = &(int){8};
long long *gl = &(long long){0x100000002LL};
char *gc = &(char){'z'};
unsigned long *gu = &(unsigned long){5};
struct P *ps = &(struct P){3, 4};
PT *pt = &(PT){.y = 6};
int *(*gpp) = &(int *){0};
void *gv = &(int){9};
int main(void)
{
    *gp += 1;
    return *gp != 9 || (int) (*gl >> 32) != 1 || (int) *gl != 2 || *gc != 'z' ||
           *gu != 5 || ps->x != 3 || ps->y != 4 || pt->y != 6 || pt->x != 0 ||
           *gpp != 0 || *(int *) gv != 9;
}
