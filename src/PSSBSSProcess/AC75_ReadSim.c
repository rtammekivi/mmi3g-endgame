/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x1640];
    int simReady;
    char pad1644[0x1678 - 0x1644];
    char at[4];
};

extern char s_083557b8[] __asm__("s_083557b8");

int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_ReadSimStep(struct AC75 *d) __asm__("FUN_08168fa8");

void AC75_ReadSim(struct AC75 *d) __asm__("FUN_08169018");

void AC75_ReadSim(struct AC75 *d)
{
    if (d->simReady != 0)
        FUN_081672e4(d->at, s_083557b8, 1000, 0, 10000, AC75_ReadSimStep, d);
}
