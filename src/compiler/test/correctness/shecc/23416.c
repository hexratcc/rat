// expect: 0
_Pragma("vendor_extension ignored payload")
#define DO_PRAGMA(value) _Pragma(#value)
DO_PRAGMA(another_extension ignored)
int main(void) { return 0; }
