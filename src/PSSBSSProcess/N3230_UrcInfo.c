/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x904];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void N3230_UrcInfo(struct N3230 *h, char **line, int *status) __asm__("FUN_08175b00");

void N3230_UrcInfo(struct N3230 *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
