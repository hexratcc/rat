// expect: 8
struct pair { int first; int second; };
int main(void) {
    struct pair *values = (struct pair[]){ {1, 2}, {3, 4} };
    return values[0].first + values[1].second + values[1].first;
}
