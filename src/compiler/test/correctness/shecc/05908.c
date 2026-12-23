// expect: 0
int a = 1, b = 2;
const int ca = 3, cb = 4;
int *const arr[2] = {&a, &b};
int *const arr2[2] = {&b, &a};
const int *carr[2] = {&ca, &cb};
typedef int *const cip;
typedef cip (*crow_t)[2];
int main(void)
{
    int *const (*r)[2] = &arr;
    crow_t t = &arr;
    const int *(*q)[2] = &carr;
    r = &arr2;
    t = &arr2;
    (*q)[0] = &cb;
    q[0][1] = &ca;
    (*q)[1]++;
    q[0][1]--;
    *(*r)[0] = 5;
    *t[0][1] += 1;
    return b != 5 || a != 2 || *(*q)[0] != 4 || *q[0][1] != 3 ||
           *(*t)[0] != 5;
}
