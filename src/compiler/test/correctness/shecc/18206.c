// expect: 15
struct named_text { char text[6]; int tag; } global_text = {"hi", 7};
int main(void) {
    struct named_text local_text = {"ok", 9};
    return global_text.text[0] + global_text.text[1] + global_text.text[2] +
           global_text.tag + local_text.text[0] + local_text.text[1] +
           local_text.text[2] + local_text.tag - 428;
}
