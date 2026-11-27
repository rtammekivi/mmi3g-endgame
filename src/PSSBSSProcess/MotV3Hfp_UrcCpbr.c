/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotV3Hfp {
    char pad0[0x7e0];
    char pb[4];
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");

void MotV3Hfp_UrcCpbr(struct MotV3Hfp *h, char **line, int *status) __asm__("FUN_0818f700");

void MotV3Hfp_UrcCpbr(struct MotV3Hfp *h, char **line, int *status)
{
    FUN_081a39f8(h->pb, line, status, FUN_08046bc4, 0, 0);
}
