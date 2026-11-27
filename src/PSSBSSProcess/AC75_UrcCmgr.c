/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

int FUN_081a6f0c(void *s, char **p, int *status) __asm__("FUN_081a6f0c");

void AC75_UrcCmgr(struct AC75 *d, char **p, int *status) __asm__("FUN_0816bf28");

void AC75_UrcCmgr(struct AC75 *d, char **p, int *status)
{
    FUN_081a6f0c(d->sms, p, status);
}
