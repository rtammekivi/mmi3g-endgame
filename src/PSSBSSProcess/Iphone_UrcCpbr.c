/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Iphone {
    char pad0[0x98];
    int charset;
    char pad9c[0x7ec - 0x9c];
    char pb[4];
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int gsm0_To_utf8() __asm__("FUN_08046e9c");

void Iphone_UrcCpbr(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b0fc");

void Iphone_UrcCpbr(struct Iphone *h, char **line, int *status)
{
    if (h->charset == 4)
        FUN_081a39f8(h->pb, line, status, FUN_08046bc4, 0, 0);
    else if (h->charset == 11)
        FUN_081a39f8(h->pb, line, status, 0, 0, 0);
    else
        FUN_081a39f8(h->pb, line, status, gsm0_To_utf8, 0, 0);
}
