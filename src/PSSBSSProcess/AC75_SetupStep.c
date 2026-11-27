/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x250];
    char flags[0x624 - 0x250];
    char setupAt[0x644 - 0x624];
    char **setupCmd;
    char pad648[0x1318 - 0x648];
    char t1318[4];
};

int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *), struct AC75 *d) __asm__("FUN_081672e4");
int FUN_081674ac(void *s, int n, int v) __asm__("FUN_081674ac");
void FUN_081a677c(void *t) __asm__("FUN_081a677c");

void AC75_SetupStep(struct AC75 *d) __asm__("FUN_0816875c");

void AC75_SetupStep(struct AC75 *d)
{
    char *cmd = *d->setupCmd;

    if (cmd != 0
        && FUN_081672e4(d->setupAt, cmd, 1000, 0, 3000, AC75_SetupStep, d) == 0
        && *++d->setupCmd == 0) {
        FUN_081674ac(d->flags, 19, 1);
        FUN_081674ac(d->flags, 25, 1);
        FUN_081a677c(d->t1318);
    }
}
