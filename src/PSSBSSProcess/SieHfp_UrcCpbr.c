/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x828];
    char pb[4];
};

int FUN_081a39f8(void *pb, char **line, int *status, int (*cb)(), int a, int b) __asm__("FUN_081a39f8");
int FUN_08046bc4() __asm__("FUN_08046bc4");

void SieHfp_UrcCpbr(struct SieHfp *d, char **p, int *status) __asm__("FUN_08189ca0");

void SieHfp_UrcCpbr(struct SieHfp *d, char **p, int *status)
{
    FUN_081a39f8(d->pb, p, status, FUN_08046bc4, 0, 0);
}
