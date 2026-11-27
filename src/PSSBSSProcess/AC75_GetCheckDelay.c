/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
};

int GPhoneSrv_GetSignal(struct GPhoneSrv *d) __asm__("FUN_0815b3de");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");

int AC75_GetCheckDelay(struct AC75 *d, int busy) __asm__("FUN_0816934c");

int AC75_GetCheckDelay(struct AC75 *d, int busy)
{
    int ret = 3000;

    if (GPhoneSrv_GetSignal(d->srv) == 1)
        ret = 0;
    else
        switch (GPhoneSrv_GetState(d->srv)) {
        case 2:
            if (busy == 0)
                ret = 0;
            break;
        case 3:
        case 5:
        case 9:
            if (busy == 0)
                ret *= 10;
            break;
        case 7:
            ret = 0;
            break;
        default:
            if (busy != 0)
                ret = 1000;
            break;
        }
    return ret;
}
