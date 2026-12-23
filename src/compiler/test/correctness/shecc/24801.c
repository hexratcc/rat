// expect: 42
#define SET_VAR(var, value) var = value
int main()
{
    int z = 0;
    SET_VAR(z, 42);
    return z;
}
