/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

void FUN_081a7390(void *sms, char **line, int *status) __asm__("FUN_081a7390");

void AC75_UrcPrompt(struct AC75 *d, char **line, int *status) __asm__("FUN_0816d1f8");

void AC75_UrcPrompt(struct AC75 *d, char **line, int *status)
{
    FUN_081a7390(d->sms, line, status);
}
