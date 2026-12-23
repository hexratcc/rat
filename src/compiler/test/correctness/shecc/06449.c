// expect: 4
struct packet { int value; char data[]; };
struct packet *packets[2];
typedef struct packet *packet_ptr;
packet_ptr typedef_packets[2];
int main(void) {
    return (sizeof(packets) == 2 * sizeof(struct packet *)) +
           (sizeof packets == 2 * sizeof(struct packet *)) +
           (sizeof(typedef_packets) == 2 * sizeof(packet_ptr)) +
           (sizeof typedef_packets == 2 * sizeof(packet_ptr));
}
