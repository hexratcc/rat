#include <stdio.h>
#include <time.h>

static clock_t started;

void initialise_board(void) {}

void start_trigger(void) { started = clock(); }

// bench mode reads this line
void stop_trigger(void) { printf("elapsed: %f\n", (double)(clock() - started) / CLOCKS_PER_SEC); }
