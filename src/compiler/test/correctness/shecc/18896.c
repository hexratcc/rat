// expect: 9
struct external;
typedef struct external external_t;
extern struct external direct;
extern external_t alias;
struct external { int value; };
struct external direct = {4};
external_t alias = {5};
int main(void) { return direct.value + alias.value; }
