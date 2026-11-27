/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

void FUN_081a7220(void *sms, char **line, int *status) __asm__("FUN_081a7220");

void AC75_UrcCSCA(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c994");

void AC75_UrcCSCA(struct AC75 *d, char **line, int *status)
{
    FUN_081a7220(d->sms, line, status);
}
