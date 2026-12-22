// expect: 25
typedef struct {
    int width;
    int height;
} rect_t;

int main() {
    rect_t rectangle;
    rectangle.width = 5;
    rectangle.height = 5;
    return rectangle.width * rectangle.height;
}
