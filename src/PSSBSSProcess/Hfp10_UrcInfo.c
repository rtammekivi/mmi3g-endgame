/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10 {
    char pad0[0x7a8];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Hfp10_UrcInfo(struct Hfp10 *h, char **line, int *status) __asm__("FUN_08173654");

void Hfp10_UrcInfo(struct Hfp10 *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
