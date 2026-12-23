// expect: 5
int global_sizeof_string = sizeof("abc");
int global_sizeof_grouped_string = (sizeof(("a" "bc")));
int global_sizeof_string_sum = 1 + sizeof("a\0b");
int global_sizeof_wstring = sizeof(L"ab") / sizeof(L"");
int global_sizeof_grouped_wstring = sizeof(((L"a" L"b"))) / sizeof(L"");
int main(void) {
    return (global_sizeof_string == 4) + (global_sizeof_grouped_string == 4) +
           (global_sizeof_string_sum == 5) + (global_sizeof_wstring == 3) +
           (global_sizeof_grouped_wstring == 3);
}
