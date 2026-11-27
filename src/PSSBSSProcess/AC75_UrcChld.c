/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x250];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void AC75_UrcChld(struct AC75 *d, char **p, int *status) __asm__("FUN_0816bd54");

void AC75_UrcChld(struct AC75 *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
