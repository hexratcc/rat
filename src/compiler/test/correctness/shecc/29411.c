// expect: 16
struct packet { int count; int values[]; };
int main(void) {
    int storage[4] = {0};
    struct packet *packet = (struct packet *)storage;
    packet->count = 3;
    packet->values[0] = 3;
    packet->values[1] = 5;
    packet->values[2] = 4;
    return packet->count + packet->values[0] + packet->values[1] +
           packet->values[2] + (sizeof(struct packet) == sizeof(int));
}
