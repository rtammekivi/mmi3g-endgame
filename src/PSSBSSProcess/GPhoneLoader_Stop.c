/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneLoader {
    unsigned int started : 1;
    unsigned int fR : 1;
    unsigned int fE : 1;
    unsigned int : 29;
    char pad04[0x1c - 0x04];
    char timer[0x60 - 0x1c];
    char sem[0x64 - 0x60];
    char mutex[0x188 - 0x64];
    char dev[0x1ec - 0x188];
    char thread[0x10];
};

char *GPhoneLoader_FlagString(struct GPhoneLoader *l) __asm__("FUN_08162874");
int FUN_08167e48(void *p) __asm__("FUN_08167e48");
int FUN_08167764(void *p) __asm__("FUN_08167764");
int FUN_0816745c(void *p) __asm__("FUN_0816745c");
int FUN_081672d2(void *p) __asm__("FUN_081672d2");
int FUN_08163410(void *p) __asm__("FUN_08163410");

int GPhoneLoader_Stop(struct GPhoneLoader *l) __asm__("FUN_081628f0");

int GPhoneLoader_Stop(struct GPhoneLoader *l)
{
    int ret = 0;

    GPhoneLoader_FlagString(l);
    if (l == 0)
        return -9999;
    if (l->started == 0) {
        ret = -100;
    } else {
        l->started = 0;
        FUN_08167e48(l->dev);
        FUN_08167764(l->mutex);
        FUN_0816745c(l->sem);
        FUN_081672d2(l->thread);
        FUN_08163410(l->timer);
    }
    return ret;
}
