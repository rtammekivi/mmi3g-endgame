/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SimService {
    void *owner;
    char pad04[0x08 - 0x04];
    void *procThread;
    void *timerThread;
    void *procSema;
    void *procSema2;
    void *timerSema;
    int procRunning;
    int timerRunning;
    void *buf24;
    void *buf28;
    void *buf2c;
    void *buf30;
    void *buf34;
    void *buf38;
    void *buf3c;
    void *buf40;
    void *buf44;
    void *buf48;
    void *buf4c;
    char pad50[0x58 - 0x50];
    void *mutex58;
    char pad5c[0x64 - 0x5c];
    void *mutex64;
    char pad68[0x70 - 0x68];
    void *gcf70;
    void *gcf74;
    void *buf78;
    void *buf7c;
    void *codecMgr;
    char pad84[0x88 - 0x84];
    void *buf88;
    char pad8c[0x700 - 0x8c];
    void *eventMgr;
};

int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int SimService_DeInit(struct SimService **pp) __asm__("FUN_08154634");

int SimService_DeInit(struct SimService **pp)
{
    int failed = 0;
    struct SimService *s;
    void *ret = 0;

    if (pp == 0 || (s = *pp) == 0) {
        failed = 1;
    } else {
        if (s->timerRunning != 0) {
            StarRec_PAL_SemaSignal(s->timerSema);
            StarRec_PAL_ThreadWait(s->timerThread, &ret);
            StarRec_PAL_ThreadDeInit(&s->timerThread);
        }
        if (s->procRunning != 0) {
            StarRec_PAL_SemaSignal(s->procSema2);
            StarRec_PAL_SemaSignal(s->procSema);
            StarRec_PAL_ThreadWait(s->procThread, &ret);
            StarRec_PAL_ThreadDeInit(&s->procThread);
        }
        if (s->gcf70 != 0) {
            GCFStruct_FreeGCFStruct(s->gcf70);
            s->gcf70 = 0;
        }
        if (s->gcf74 != 0) {
            GCFStruct_FreeGCFStruct(s->gcf74);
            s->gcf74 = 0;
        }
        if (s->eventMgr != 0)
            EventMgr_DeInit(&s->eventMgr);
        if (s->codecMgr != 0)
            StarRec_StrCodecMgrDeInit(&s->codecMgr);
        if (s->mutex58 != 0)
            StarRec_PAL_MutexDeInit(&s->mutex58);
        if (s->mutex64 != 0)
            StarRec_PAL_MutexDeInit(&s->mutex64);
        if (s->procSema != 0)
            StarRec_PAL_SemaDeInit(&s->procSema);
        if (s->timerSema != 0)
            StarRec_PAL_SemaDeInit(&s->timerSema);
        if (s->procSema2 != 0)
            StarRec_PAL_SemaDeInit(&s->procSema2);
        if (s->buf4c != 0) {
            internStarRec_PAL_free(s->buf4c);
            s->buf4c = 0;
        }
        if (s->buf38 != 0) {
            internStarRec_PAL_free(s->buf38);
            s->buf38 = 0;
        }
        if (s->buf34 != 0) {
            internStarRec_PAL_free(s->buf34);
            s->buf34 = 0;
        }
        if (s->buf30 != 0) {
            internStarRec_PAL_free(s->buf30);
            s->buf30 = 0;
        }
        if (s->buf2c != 0) {
            internStarRec_PAL_free(s->buf2c);
            s->buf2c = 0;
        }
        if (s->buf3c != 0) {
            internStarRec_PAL_free(s->buf3c);
            s->buf3c = 0;
        }
        if (s->buf40 != 0) {
            internStarRec_PAL_free(s->buf40);
            s->buf40 = 0;
        }
        if (s->buf44 != 0) {
            internStarRec_PAL_free(s->buf44);
            s->buf44 = 0;
        }
        if (s->buf48 != 0) {
            internStarRec_PAL_free(s->buf48);
            s->buf48 = 0;
        }
        if (s->buf7c != 0) {
            internStarRec_PAL_free(s->buf7c);
            s->buf7c = 0;
        }
        if (s->buf78 != 0) {
            internStarRec_PAL_free(s->buf78);
            s->buf78 = 0;
        }
        if (s->buf88 != 0) {
            internStarRec_PAL_free(s->buf88);
            s->buf88 = 0;
        }
        internStarRec_PAL_free(s);
        *pp = 0;
    }
    return failed;
}
