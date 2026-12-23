// expect: 12
struct tally { int count; int values[2]; };
int next_tally(void)
{
    static struct tally state = {1, {2, 3}};
    state.count++;
    state.values[0]++;
    return state.count + state.values[0];
}
int main(void) { return next_tally() + next_tally(); }
