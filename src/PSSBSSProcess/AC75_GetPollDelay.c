/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    char pad4[0x16c - 4];
};

struct AC75 {
    unsigned int f0 : 1;
    unsigned int pendingJob : 1;
    unsigned int : 30;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0x250 - 0x1c];
    unsigned char flags[0x66c - 0x250];
    char job66c[0xd98 - 0x66c];
    char ind[0xebc - 0xd98];
    char slcc[4];
};

int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int AC75_GetPollDelay(struct AC75 *d, int busy) __asm__("FUN_0816926c");

int AC75_GetPollDelay(struct AC75 *d, int busy)
{
    int ret = 0;
    struct GPhoneSrvLine *lines;
    int i;
    int v;

    GPhoneSrv_SyncLines(d->srv);
    if (GPhoneFlags_TestBit(d->flags, 19)) {
        FUN_081a240c(d->slcc);
    } else {
        if (busy == 0) {
            GPhoneSrv_GetCalls(d->srv, &lines);
            for (i = 0; i < 7; i++)
                if (lines[i].state != 0)
                    ret++;
        }
        v = GPhoneInd_GetValue(d->ind, 0);
        if (ret != 0 || v > 0)
            ret = 1000;
        else
            ret = 0;
        if (GPhoneJob_GetState(d->job66c) == 1 && d->pendingJob) {
            GPhoneJob_Trigger(d->job66c);
            d->pendingJob = 0;
        }
    }
    return ret;
}
