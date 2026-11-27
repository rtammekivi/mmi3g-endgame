/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv {
    char pad0[0x4104];
    unsigned int activity;
};

void GPhoneSrv_NotifyParam(struct GPhoneSrv *s, int type) __asm__("FUN_0815ad10");

int GPhoneSrv_SetActivity(struct GPhoneSrv *s, unsigned int activity) __asm__("FUN_0815caa8");

int GPhoneSrv_SetActivity(struct GPhoneSrv *s, unsigned int activity)
{
    int ret = 0;

    if (s == 0)
        return -9999;
    if (activity > 1)
        ret = -201;
    else if (s->activity != activity) {
        s->activity = activity;
        GPhoneSrv_NotifyParam(s, 28);
    }
    return ret;
}
