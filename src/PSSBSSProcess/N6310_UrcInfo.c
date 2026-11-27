/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N6310 {
    char pad0[0x714];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void N6310_UrcInfo(struct N6310 *h, char **line, int *status) __asm__("FUN_08177d70");

void N6310_UrcInfo(struct N6310 *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
