/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp {
    char pad0[0x6f0];
    char pb[4];
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int gsm0_To_utf8() __asm__("FUN_08046e9c");

void Hfp_UrcCpbr(struct Hfp *h, char **line, int *status) __asm__("FUN_08170920");

void Hfp_UrcCpbr(struct Hfp *h, char **line, int *status)
{
    FUN_081a39f8(h->pb, line, status, gsm0_To_utf8, 0, 0);
}
