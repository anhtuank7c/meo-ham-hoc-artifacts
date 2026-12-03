#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUC_CHUA 100

typedef enum {
    LENH_KHONG_HOP_LE = -1,
    LENH_THOAT,
    LENH_THEM, LENH_XONG, LENH_IN
} Lenh;

typedef enum { CHUA_XONG, DA_XONG } TrangThai;

typedef struct {
    char ten[80];
    TrangThai trang_thai;
} Task;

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

static int them_viec(Task danh_sach[], int n) {
    if (n == SUC_CHUA) {
        puts("Danh sach da day.");
        return n;
    }
    Task viec = {.trang_thai = CHUA_XONG};
    if (!doc_dong("Ten viec: ", viec.ten, sizeof viec.ten) || viec.ten[0] == '\0') {
        puts("Ten viec khong hop le.");
        return n;
    }
    danh_sach[n] = viec;
    return n + 1;
}

static void danh_dau_xong(Task danh_sach[], int n) {
    long long so = doc_so("So thu tu: ", 1, n);
    if (so < 1) {
        puts("So thu tu khong hop le.");
        return;
    }
    danh_sach[so - 1].trang_thai = DA_XONG;
}

static void in_danh_sach(const Task danh_sach[], int n) {
    if (n == 0) {
        puts("Chua co viec.");
    }
    for (int i = 0; i < n; i++) {
        char dau = danh_sach[i].trang_thai == DA_XONG ? 'x' : ' ';
        printf("%d. [%c] %s\n", i + 1, dau, danh_sach[i].ten);
    }
}

int main(void) {
    Task danh_sach[SUC_CHUA];
    int n = 0;

    for (;;) {
        Lenh chon = (Lenh)doc_so("1=Them 2=Xong 3=In 0=Thoat | Chon: ", LENH_THOAT, LENH_IN);
        if (chon == LENH_THOAT ||
            (chon == LENH_KHONG_HOP_LE && (feof(stdin) || ferror(stdin)))) {
            break;
        }
        switch (chon) {
        case LENH_THEM:
            n = them_viec(danh_sach, n);
            break;
        case LENH_XONG:
            danh_dau_xong(danh_sach, n);
            break;
        case LENH_IN:
            in_danh_sach(danh_sach, n);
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
