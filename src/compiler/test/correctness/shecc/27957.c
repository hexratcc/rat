// expect: 100
struct data {
    int value;
};

int main() {
    {
        struct data d;
        d.value = 100;
        return d.value;
    }
}
