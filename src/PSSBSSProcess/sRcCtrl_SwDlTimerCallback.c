/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SwDlTimerCtx {
    char pad0[8];
    void *rc;
    void *slot;
};

struct Timer {
    unsigned int start;
    unsigned int duration;
    int running;
};

unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
int RcCtrl_SwDlFsm(void *rc, void *slot, int cmd) __asm__("FUN_08104990");
int sRcCtrl_SwDlTimerCallback(int id, struct SwDlTimerCtx *ctx) __asm__("FUN_08104de4");
int Timer_Start(struct Timer *timer, unsigned short ms) __asm__("FUN_08104e08");
unsigned short Timer_Elapsed(struct Timer *timer) __asm__("FUN_08104e3c");

int sRcCtrl_SwDlTimerCallback(int id, struct SwDlTimerCtx *ctx)
{
    if (ctx != 0)
        RcCtrl_SwDlFsm(ctx->rc, ctx->slot, 8);
    return -1;
}

int Timer_Start(struct Timer *timer, unsigned short ms)
{
    if (timer == 0)
        return 1;
    timer->start = StarRec_PAL_GetTickCount();
    timer->duration = ms;
    timer->running = 1;
    return 0;
}

unsigned short Timer_Elapsed(struct Timer *timer)
{
    unsigned int elapsed;

    if (timer == 0)
        return 0;
    elapsed = StarRec_PAL_GetTickCount();
    if (elapsed < timer->start)
        elapsed = elapsed - timer->start + 4;
    else
        elapsed -= timer->start;
    if (elapsed > timer->duration)
        timer->running = 0;
    if (timer->running == 0)
        elapsed = 0;
    return elapsed;
}
