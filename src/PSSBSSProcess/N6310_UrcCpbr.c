/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N6310 {
    char pad0[0x764];
    char pb[4];
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int gsm0_To_utf8() __asm__("FUN_08046e9c");

void N6310_UrcCpbr(struct N6310 *h, char **line, int *status) __asm__("FUN_0817794c");

void N6310_UrcCpbr(struct N6310 *h, char **line, int *status)
{
    FUN_081a39f8(h->pb, line, status, gsm0_To_utf8, 0, 0);
}
