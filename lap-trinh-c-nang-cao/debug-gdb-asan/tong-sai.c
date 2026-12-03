#include <stdio.h>

int tong(int a, int b) {
    int ket_qua = a - b;  /* Loi logic: phep tinh can la a + b. */
    return ket_qua;
}

int main(void) {
    int tong_hai = tong(2, 3);
    printf("Tong: %d\n", tong_hai);
    return 0;
}
