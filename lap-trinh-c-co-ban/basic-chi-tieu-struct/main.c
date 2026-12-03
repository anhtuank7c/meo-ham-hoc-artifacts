#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUC_CHUA 100

#define GIOI_HAN_KHOAN 1000000000000LL

typedef enum {
    LENH_KHONG_HOP_LE = -1,
    LENH_THOAT,
    LENH_GHI, LENH_IN, LENH_TONG
} Lenh;

typedef struct {
    char danh_muc[40];
    long long so_tien;
} KhoanChi;

/* Doc mot dong, bo dau xuong dong. Neu dong qua dai thi bo phan du. */
static int doc_dong(const char *nhac, char dong[], int co_dong) {
    printf("%s", nhac);
    fflush(stdout);
    if (fgets(dong, co_dong, stdin) == NULL) {
        return 0;
    }

    size_t n = strlen(dong);
    if (n > 0 && dong[n - 1] == '\n') {
        dong[n - 1] = '\0';
        return 1;
    }

    int c = getchar();
    if (c == '\n' || c == EOF) {
        return 1;
    }
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
    puts("Dong qua dai.");
    return 0;
}

/* Gia tri hop le luon khong am. Tra -1 neu dong nhap sai hoac het du lieu. */
static long long doc_so(const char *nhac, long long min, long long max) {
    char dong[64];
    if (!doc_dong(nhac, dong, sizeof dong)) {
        return -1;
    }

    char *cuoi;
    errno = 0;
    long long so = strtoll(dong, &cuoi, 10);
    if (cuoi == dong || *cuoi != '\0' || errno == ERANGE || so < min || so > max) {
        return -1;
    }
    return so;
}

static int ghi_chi(KhoanChi danh_sach[], int n) {
    if (n == SUC_CHUA) {
        puts("Danh sach da day.");
        return n;
    }
    KhoanChi khoan;
    if (!doc_dong("Danh muc: ", khoan.danh_muc, sizeof khoan.danh_muc) ||
        khoan.danh_muc[0] == '\0') {
        puts("Danh muc khong hop le.");
        return n;
    }
    khoan.so_tien = doc_so("So tien (dong): ", 1, GIOI_HAN_KHOAN);
    if (khoan.so_tien < 1) {
        puts("So tien khong hop le.");
        return n;
    }
    danh_sach[n] = khoan;
    return n + 1;
}

static void in_danh_sach(const KhoanChi danh_sach[], int n) {
    if (n == 0) {
        puts("Chua co khoan chi.");
    }
    for (int i = 0; i < n; i++) {
        printf("%d. %s: %lld dong\n", i + 1, danh_sach[i].danh_muc,
               danh_sach[i].so_tien);
    }
}

static long long tinh_tong(const KhoanChi danh_sach[], int n) {
    long long tong = 0;
    for (int i = 0; i < n; i++) {
        tong += danh_sach[i].so_tien;
    }
    return tong;
}

int main(void) {
    KhoanChi danh_sach[SUC_CHUA];
    int n = 0;

    for (;;) {
        Lenh chon = (Lenh)doc_so("1=Ghi 2=In 3=Tong 0=Thoat | Chon: ", LENH_THOAT, LENH_TONG);
        if (chon == LENH_THOAT ||
            (chon == LENH_KHONG_HOP_LE && (feof(stdin) || ferror(stdin)))) {
            break;
        }
        switch (chon) {
        case LENH_GHI:
            n = ghi_chi(danh_sach, n);
            break;
        case LENH_IN:
            in_danh_sach(danh_sach, n);
            break;
        case LENH_TONG:
            printf("Tong chi: %lld dong\n", tinh_tong(danh_sach, n));
            break;
        case LENH_KHONG_HOP_LE:
            puts("Lenh khong hop le.");
            break;
        case LENH_THOAT:
            break;
        }
    }
    return 0;
}
