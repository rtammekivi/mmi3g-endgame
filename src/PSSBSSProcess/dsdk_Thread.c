/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk_result {
    int status;
    unsigned short code;
};

struct dsdk {
    char pad0[28];
    int busy;
    void (*cb)(struct dsdk_result *res, void *arg);
    void *cbArg;
    char pad40[44];
    void *sml;
    char pad88[0x17c - 88];
    void *thread;
    int aborted;
    unsigned short sessionId;
};

void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int sml_Run(void *s) __asm__("FUN_080b3078");
int sml_Process(void *s) __asm__("FUN_080b31e4");
int sml_Free(void *s, unsigned short *sessionId) __asm__("FUN_080b3140");

void *dsdk_Thread(struct dsdk *d) __asm__("FUN_080908ac");

void *dsdk_Thread(struct dsdk *d)
{
    struct dsdk_result res;
    int st = 2;
    int e = 0;
    unsigned int count = 0;

    do {
        if (st == 2)
            e = StarRec_PAL_SemaWait(d->thread);
        if (e == 0) {
            BSS_Lock();
            st = sml_Run(d->sml);
            BSS_Unlock();
            switch (st) {
            case 2:
                count = 0;
                break;
            case 12:
                if (count > 9) {
                    BSS_Lock();
                    st = sml_Process(d->sml);
                    BSS_Unlock();
                    if (st != 0)
                        st = 2;
                } else {
                    count++;
                    StarRec_PAL_msleep(1000);
                }
                break;
            }
        }
    } while (e == 0 && (st == 2 || st == 12));
    res.status = 1;
    if (st == 0) {
        BSS_Lock();
        st = sml_Free(d->sml, &d->sessionId);
        BSS_Unlock();
        if (st == 0) {
            if (d->aborted == 0) {
                if (d->sessionId == 200)
                    res.status = 0;
                else {
                    res.status = 1;
                    res.code = d->sessionId;
                }
            } else
                res.status = 2;
        }
    }
    if (d->cb)
        d->cb(&res, d->cbArg);
    d->busy = 0;
    return &d->sessionId;
}
