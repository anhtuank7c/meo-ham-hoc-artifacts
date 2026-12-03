#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUC_CHUA 100

typedef enum {
    LENH_KHONG_HOP_LE = -1,
    LENH_THOAT,
    LENH_THEM, LENH_BAU, LENH_KET_QUA
} Lenh;

typedef struct {
    char ten[60];
    long long phieu;
} UngVien;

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

static int them_ung_vien(UngVien danh_sach[], int n) {
    if (n == SUC_CHUA) {
        puts("Danh sach da day.");
        return n;
    }
    UngVien ung_vien = {.phieu = 0};
    if (!doc_dong("Ten ung vien: ", ung_vien.ten, sizeof ung_vien.ten) ||
        ung_vien.ten[0] == '\0') {
        puts("Ten ung vien khong hop le.");
        return n;
    }
    danh_sach[n] = ung_vien;
    return n + 1;
}

static void bo_phieu(UngVien danh_sach[], int n) {
    long long so = doc_so("So ung vien: ", 1, n);
    if (so < 1) {
        puts("So ung vien khong hop le.");
        return;
    }
    if (danh_sach[so - 1].phieu == LLONG_MAX) {
        puts("Da dat gioi han phieu.");
        return;
    }
    danh_sach[so - 1].phieu++;
}

static int tim_dan_dau(const UngVien danh_sach[], int n) {
    if (n == 0) {
        return -1;
    }
    int tot_nhat = 0;
    for (int i = 1; i < n; i++) {
        if (danh_sach[i].phieu > danh_sach[tot_nhat].phieu) {
            tot_nhat = i;
        }
    }
    return tot_nhat;
}

static void in_ket_qua(const UngVien danh_sach[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d. %s: %lld phieu\n", i + 1, danh_sach[i].ten, danh_sach[i].phieu);
    }
    int i = tim_dan_dau(danh_sach, n);
    if (i == -1 || danh_sach[i].phieu == 0) {
        puts("Chua co phieu.");
    } else {
        printf("Dan dau: %s (%lld phieu)\n", danh_sach[i].ten, danh_sach[i].phieu);
    }
}

int main(void) {
    UngVien danh_sach[SUC_CHUA];
    int n = 0;

    for (;;) {
        Lenh chon = (Lenh)doc_so("1=Them 2=Bau 3=Ket qua 0=Thoat | Chon: ", LENH_THOAT, LENH_KET_QUA);
        if (chon == LENH_THOAT ||
            (chon == LENH_KHONG_HOP_LE && (feof(stdin) || ferror(stdin)))) {
            break;
        }
        switch (chon) {
        case LENH_THEM:
            n = them_ung_vien(danh_sach, n);
            break;
        case LENH_BAU:
            bo_phieu(danh_sach, n);
            break;
        case LENH_KET_QUA:
            in_ket_qua(danh_sach, n);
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
