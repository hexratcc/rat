// expect: 10
struct pair { int first; int second; };
int main(void) {
    struct pair *values = (struct pair[]){
        [3] = {.second = 3}, [1] = {.first = 1}, [4] = {.second = 6}
    };
    return values[0].first + values[0].second + values[1].first +
           values[2].second + values[3].second + values[4].second;
}
