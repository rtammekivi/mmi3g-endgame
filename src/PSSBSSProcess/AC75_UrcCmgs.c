/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

int FUN_081a7058(void *s, char **p, int *status) __asm__("FUN_081a7058");

void AC75_UrcCmgs(struct AC75 *d, char **p, int *status) __asm__("FUN_0816bf44");

void AC75_UrcCmgs(struct AC75 *d, char **p, int *status)
{
    FUN_081a7058(d->sms, p, status);
}
