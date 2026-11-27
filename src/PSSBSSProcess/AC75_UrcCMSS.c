/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

void FUN_081a7128(void *sms, char **line, int *status) __asm__("FUN_081a7128");

void AC75_UrcCMSS(struct AC75 *d, char **line, int *status) __asm__("FUN_0816bf7c");

void AC75_UrcCMSS(struct AC75 *d, char **line, int *status)
{
    FUN_081a7128(d->sms, line, status);
}
