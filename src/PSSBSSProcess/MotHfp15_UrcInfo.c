/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x9e4];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void MotHfp15_UrcInfo(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_08195a24");

void MotHfp15_UrcInfo(struct MotHfp15 *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
