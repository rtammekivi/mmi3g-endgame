/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct NetAccessItem {
    void *data;
};

struct SermuxPort {
    int id;
    int open;
    char name[48];
    int pending;
};

struct NetAccess {
    void *owner;
    void *config;
    char pad08[0x0c - 0x08];
    void *readThread;
    void *readSema;
    int readRunning;
    void *mutex18;
    void *thread1c;
    void *sema20;
    int running24;
    void *mutex28;
    void *thread2c;
    void *sema30;
    int running34;
    void *thread38;
    void *sema3c;
    int running40;
    void *mutex44;
    void *thread48;
    void *sema4c;
    int running50;
    void *mutex54;
    char pad58[0x5c - 0x58];
    void *io;
    char pad60[0x90 - 0x60];
    void *nad;
    char pad94[0xa4 - 0x94];
    void *bufA4;
    char pada8[0x168 - 0xa8];
    void *buf168;
    void *buf16c;
    void *buf170;
    void *buf174;
    void *buf178;
    char pad17c[0x18c - 0x17c];
    int mode;
    char pad190[0x1a4 - 0x190];
    void *sema1a4;
    char pad1a8[0x1b4 - 0x1a8];
    void *gcf1b4;
    char pad1b8[0x2bc - 0x1b8];
    void *gcf2bc;
    char pad2c0[0x3cc - 0x2c0];
    void *buf3cc;
    void *buf3d0;
    char pad3d4[0x3e0 - 0x3d4];
    struct SermuxPort port[5];
    int connected;
    int nports;
    int nmux;
    char pad518[0x524 - 0x518];
    void *buf524;
    char pad528[0x53c - 0x528];
    void *gcf53c;
    void *gcf540;
    void *gcf544[8];
    void *queue564[8];
    char pad584[0x7f8 - 0x584];
    void *codecMgr;
    void *eventMgr;
};

int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
void sNetAccess_CloseSermuxPorts(struct NetAccess *n, int wait) __asm__("FUN_0814f17c");
void sNetAccess_ResetSermuxPorts(struct NetAccess *n) __asm__("FUN_0814f120");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *mq, struct NetAccessItem **item) __asm__("FUN_08047adc");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
void closeNetAccessIO(void **io) __asm__("FUN_081545a0");
int StarRec_PAL_NADClose(void **nad) __asm__("FUN_080487c4");
int ConfigMgr_DeInit(void **cfg) __asm__("FUN_08048a10");
int NetAccess_DeInit(struct NetAccess **pp) __asm__("FUN_0814f2ac");

int NetAccess_DeInit(struct NetAccess **pp)
{
    int failed = 0;
    struct NetAccess *n;
    struct MsgQueueStatus st;
    void *ret = 0;
    struct NetAccessItem *item = 0;
    int i;
    int cnt;
    register int num asm ("r1");
    int j;
    struct SermuxPort *port;

    if (pp == 0) {
        failed = 1;
    } else if ((n = *pp) == 0) {
        failed = 1;
    } else {
        if (n->running24 != 0) {
            StarRec_PAL_SemaSignal(n->sema20);
            StarRec_PAL_ThreadWait(n->thread1c, &ret);
        }
        StarRec_PAL_ThreadDeInit(&n->thread1c);
        if (n->readRunning != 0) {
            if (n->mode == 4 && n->nmux != 0)
                sNetAccess_CloseSermuxPorts(n, 1);
            StarRec_PAL_SemaSignal(n->readSema);
            StarRec_PAL_ThreadWait(n->readThread, &ret);
            if (n->mode == 4)
                sNetAccess_ResetSermuxPorts(n);
        }
        StarRec_PAL_ThreadDeInit(&n->readThread);
        if (n->running34 != 0) {
            StarRec_PAL_SemaSignal(n->sema30);
            StarRec_PAL_ThreadWait(n->thread2c, &ret);
        }
        StarRec_PAL_ThreadDeInit(&n->thread2c);
        if (n->running40 != 0) {
            StarRec_PAL_SemaSignal(n->sema3c);
            StarRec_PAL_ThreadWait(n->thread38, &ret);
        }
        StarRec_PAL_ThreadDeInit(&n->thread38);
        if (n->running50 != 0) {
            StarRec_PAL_SemaSignal(n->sema4c);
            StarRec_PAL_ThreadWait(n->thread48, &ret);
        }
        StarRec_PAL_ThreadDeInit(&n->thread48);
        if (n->gcf1b4 != 0) {
            GCFStruct_FreeGCFStruct(n->gcf1b4);
            n->gcf1b4 = 0;
        }
        if (n->gcf2bc != 0) {
            GCFStruct_FreeGCFStruct(n->gcf2bc);
            n->gcf2bc = 0;
        }
        if (n->sema1a4 != 0)
            StarRec_PAL_SemaDeInit(&n->sema1a4);
        if (n->readSema != 0)
            StarRec_PAL_SemaDeInit(&n->readSema);
        if (n->sema20 != 0)
            StarRec_PAL_SemaDeInit(&n->sema20);
        if (n->sema30 != 0)
            StarRec_PAL_SemaDeInit(&n->sema30);
        if (n->sema3c != 0)
            StarRec_PAL_SemaDeInit(&n->sema3c);
        if (n->sema4c != 0)
            StarRec_PAL_SemaDeInit(&n->sema4c);
        if (n->mutex18 != 0)
            StarRec_PAL_MutexDeInit(&n->mutex18);
        if (n->mutex28 != 0)
            StarRec_PAL_MutexDeInit(&n->mutex28);
        if (n->mutex44 != 0)
            StarRec_PAL_MutexDeInit(&n->mutex44);
        if (n->mutex54 != 0)
            StarRec_PAL_MutexDeInit(&n->mutex54);
        if (n->gcf53c != 0) {
            GCFStruct_FreeGCFStruct(n->gcf53c);
            n->gcf53c = 0;
        }
        if (n->gcf540 != 0) {
            GCFStruct_FreeGCFStruct(n->gcf540);
            n->gcf540 = 0;
        }
        num = n->nmux;
        cnt = num;
        if (num == 0)
            cnt = 1;
        for (i = 0; i < cnt; i++) {
            if (n->gcf544[i] != 0) {
                GCFStruct_FreeGCFStruct(n->gcf544[i]);
                n->gcf544[i] = 0;
            }
            if (n->queue564[i] != 0) {
                MsgQueue_GetStatus(n->queue564[i], &st);
                while (st.count-- != 0) {
                    MsgQueue_ReceiveMsg(n->queue564[i], &item);
                    internStarRec_PAL_free(item->data);
                    item->data = 0;
                    internStarRec_PAL_free(item);
                    item = 0;
                }
                MsgQueue_DeInit(&n->queue564[i]);
            }
        }
        for (j = 1; j <= 4; j++) {
            port = &n->port[j];
            port->id = 0;
            port->open = 0;
            port->name[0] = 0;
            port->pending = 0;
        }
        if (n->buf524 != 0) {
            internStarRec_PAL_free(n->buf524);
            n->buf524 = 0;
        }
        if (n->eventMgr != 0)
            EventMgr_DeInit(&n->eventMgr);
        if (n->codecMgr != 0)
            StarRec_StrCodecMgrDeInit(&n->codecMgr);
        if (n->io != 0)
            closeNetAccessIO(&n->io);
        if (n->nad != 0)
            StarRec_PAL_NADClose(&n->nad);
        if (n->bufA4 != 0) {
            internStarRec_PAL_free(n->bufA4);
            n->bufA4 = 0;
        }
        if (n->buf168 != 0) {
            internStarRec_PAL_free(n->buf168);
            n->buf168 = 0;
        }
        if (n->buf174 != 0) {
            internStarRec_PAL_free(n->buf174);
            n->buf174 = 0;
        }
        if (n->buf170 != 0) {
            internStarRec_PAL_free(n->buf170);
            n->buf170 = 0;
        }
        if (n->buf16c != 0) {
            internStarRec_PAL_free(n->buf16c);
            n->buf16c = 0;
        }
        if (n->buf178 != 0) {
            internStarRec_PAL_free(n->buf178);
            n->buf178 = 0;
        }
        if (n->config != 0)
            ConfigMgr_DeInit(&n->config);
        if (n->buf3cc != 0) {
            internStarRec_PAL_free(n->buf3cc);
            n->buf3cc = 0;
        }
        if (n->buf3d0 != 0) {
            internStarRec_PAL_free(n->buf3d0);
            n->buf3d0 = 0;
        }
        internStarRec_PAL_free(n);
        *pp = 0;
    }
    return failed;
}
