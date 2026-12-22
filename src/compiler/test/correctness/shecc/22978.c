// expect: 12
enum api_state { api_ready = 5 };
enum api_state echo_api_state(const enum api_state value)
{
    return value;
}
int main(void)
{
    return echo_api_state(api_ready) + sizeof(enum api_state) + 3;
}
