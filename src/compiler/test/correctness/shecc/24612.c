// expect: 42
#define PLUSEQ +##=
#define OBJ pre##fix
int prefix = 41;
int main()
{
    int x = 1;
    x PLUSEQ prefix;
    return x;
}
