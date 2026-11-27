/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x648];
    char at[0x668 - 0x648];
    char **cmd;
};

int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *), struct AC75 *d) __asm__("FUN_081672e4");

void AC75_PostInitStep(struct AC75 *d) __asm__("FUN_081688d8");

void AC75_PostInitStep(struct AC75 *d)
{
    char *cmd = *d->cmd;

    if (cmd != 0 && FUN_081672e4(d->at, cmd, 1000, 0, 3000, AC75_PostInitStep, d) == 0)
        d->cmd++;
}
