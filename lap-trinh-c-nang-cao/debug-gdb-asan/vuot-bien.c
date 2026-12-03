#include <stdio.h>

int diem_tai(int i) {
    int diem[] = {7, 8, 9};
    return diem[i];
}

int main(void) {
    printf("%d\n", diem_tai(3));
    return 0;
}
