/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75Csim {
    int busy;
    int f4;
    unsigned int rec;
    unsigned int nrec;
};

struct AC75 {
    char pad0[0x163c];
    struct AC75Csim csim;
    char pad164c[0x1678 - 0x164c];
    char at[0x1698 - 0x1678];
    char cmd[4];
};

extern char s_0835579c[] __asm__("s_0835579c");

int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *), struct AC75 *d) __asm__("FUN_081672e4");

void AC75_ReadSimStep(struct AC75 *d) __asm__("FUN_08168fa8");

void AC75_ReadSimStep(struct AC75 *d)
{
    if (d->csim.rec < d->csim.nrec) {
        sprintf(d->cmd, s_0835579c, d->csim.rec * 3);
        FUN_081672e4(d->at, d->cmd, 1000, 0, 10000, AC75_ReadSimStep, d);
    }
}
