// expect: 1
int main()
{
    goto label;
label:
    int label = 1;
    return label;
}
