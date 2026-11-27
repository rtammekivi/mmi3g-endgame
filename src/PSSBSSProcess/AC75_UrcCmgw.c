/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

int FUN_081a70c0(void *s, char **p, int *status) __asm__("FUN_081a70c0");

void AC75_UrcCmgw(struct AC75 *d, char **p, int *status) __asm__("FUN_0816bf60");

void AC75_UrcCmgw(struct AC75 *d, char **p, int *status)
{
    FUN_081a70c0(d->sms, p, status);
}
