/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N6310 {
    char pad0[0x384];
    char ind[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void N6310_UrcCiev(struct N6310 *h, char **line, int *status) __asm__("FUN_08177808");

void N6310_UrcCiev(struct N6310 *h, char **line, int *status)
{
    GPhoneInd_AtStart(h->ind);
}
