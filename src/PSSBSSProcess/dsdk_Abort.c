/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk {
    char pad0[28];
    int f28;
    char pad32[52];
    void *sml;
    char pad88[0x180 - 88];
    int aborted;
};

void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int sml_Process(void *s) __asm__("FUN_080b31e4");

int dsdk_Abort(struct dsdk *d) __asm__("FUN_080907b4");

int dsdk_Abort(struct dsdk *d)
{
    int ret = 1;
    int r;

    if (d == 0)
        return 2;
    if (d->f28 == 1) {
        BSS_Lock();
        r = sml_Process(d->sml);
        BSS_Unlock();
        switch (r) {
        case 0:
        case 1:
        case 19:
            d->aborted = ret;
            break;
        default:
            ret = 0;
        }
    }
    return ret;
}
