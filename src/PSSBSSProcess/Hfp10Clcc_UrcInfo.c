/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    char pad0[0x9d8];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Hfp10Clcc_UrcInfo(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08198cc4");

void Hfp10Clcc_UrcInfo(struct Hfp10Clcc *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
