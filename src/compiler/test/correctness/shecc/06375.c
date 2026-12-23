// expect: 42
struct packet { int value; char data[]; };
int main(void) {
    char storage[sizeof(struct packet) + sizeof(long unsigned int) - 1];
    struct packet *packet = (struct packet *)storage;
    packet->value = 39;
    packet->data[0] = 3;
    return (sizeof(struct packet) == 4 ? packet->value : 0) + packet->data[0];
}
