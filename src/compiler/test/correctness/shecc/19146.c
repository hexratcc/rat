// expect: 33
int many_static_aggregates(void)
{
    static int slot00[1] = {0};
    static int slot01[1] = {1};
    static int slot02[1] = {2};
    static int slot03[1] = {3};
    static int slot04[1] = {4};
    static int slot05[1] = {5};
    static int slot06[1] = {6};
    static int slot07[1] = {7};
    static int slot08[1] = {8};
    static int slot09[1] = {9};
    static int slot10[1] = {10};
    static int slot11[1] = {11};
    static int slot12[1] = {12};
    static int slot13[1] = {13};
    static int slot14[1] = {14};
    static int slot15[1] = {15};
    static int slot16[1] = {16};
    static int slot17[1] = {17};
    static int slot18[1] = {18};
    static int slot19[1] = {19};
    static int slot20[1] = {20};
    static int slot21[1] = {21};
    static int slot22[1] = {22};
    static int slot23[1] = {23};
    static int slot24[1] = {24};
    static int slot25[1] = {25};
    static int slot26[1] = {26};
    static int slot27[1] = {27};
    static int slot28[1] = {28};
    static int slot29[1] = {29};
    static int slot30[1] = {30};
    static int slot31[1] = {31};
    static int slot32[1] = {32};
    return slot00[0] + slot32[0] + slot01[0];
}
int main(void) { return many_static_aggregates(); }
