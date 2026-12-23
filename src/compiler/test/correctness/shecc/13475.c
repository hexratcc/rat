// expect: 60
struct nested_compound_point { int x; int y; };
struct nested_compound_value {
    struct nested_compound_point point;
    int z;
};
int main(void) {
    struct nested_compound_value value = (struct nested_compound_value){
        .point = (struct nested_compound_point){10, 20}, .z = 30
    };
    return value.point.x + value.point.y + value.z;
}
