/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct RcCtrl;

int sRcCtrl_EvntModeChanged(struct RcCtrl *rc, void *gcf, int which) __asm__("FUN_08104054");
int sRcCtrl_EvntBthsModeChanged(struct RcCtrl *rc, void *gcf) __asm__("FUN_08104164");
int sRcCtrl_EvntSppModeChanged(struct RcCtrl *rc, void *gcf) __asm__("FUN_0810417c");
int sRcCtrl_EvntMainunitVersion(struct RcCtrl *rc, void *gcf) __asm__("FUN_08104194");

int sRcCtrl_EvntBthsModeChanged(struct RcCtrl *rc, void *gcf)
{
    return sRcCtrl_EvntModeChanged(rc, gcf, 4);
}

int sRcCtrl_EvntSppModeChanged(struct RcCtrl *rc, void *gcf)
{
    return sRcCtrl_EvntModeChanged(rc, gcf, 3);
}

int sRcCtrl_EvntMainunitVersion(struct RcCtrl *rc, void *gcf)
{
    int failed;

    if (rc == 0 || gcf == 0)
        failed = 1;
    else
        failed = 0;
    return failed;
}
