// expect: 10
struct pair { int first; int second; };
int main(void) {
    struct pair *values = (struct pair[3]){
        [2] = {.second = 9}, [0] = {.first = 1}
    };
    return values[0].first + values[0].second + values[1].first +
           values[1].second + values[2].first + values[2].second;
}
