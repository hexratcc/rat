// expect: 1
long long wide_value;
long long wide_return(void) { return 1LL; }
long long (*wide_callback)(void) = wide_return;
int main(void) { return (int)wide_callback() + (int)wide_value; }
