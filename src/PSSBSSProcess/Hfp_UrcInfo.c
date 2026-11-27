/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp {
    char pad0[0x6a0];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Hfp_UrcInfo(struct Hfp *h, char **line, int *status) __asm__("FUN_08170bf4");

void Hfp_UrcInfo(struct Hfp *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
