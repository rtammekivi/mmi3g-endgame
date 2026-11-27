/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N3230 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x4b4 - 0x8];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void N3230_UrcRing(struct N3230 *h, char **line, int *status) __asm__("FUN_08175b3c");

void N3230_UrcRing(struct N3230 *h, char **line, int *status)
{
    FUN_081a240c(h->clcc);
}
