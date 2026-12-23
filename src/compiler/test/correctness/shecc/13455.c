// expect: 10
struct global_compound_record { int first; int second; };
struct global_compound_record *global_compound_records =
    (struct global_compound_record[]){ {1, 2}, {3, 4} };
int main(void) {
    return global_compound_records[0].first +
           global_compound_records[1].first +
           global_compound_records[1].second +
           global_compound_records[0].second;
}
