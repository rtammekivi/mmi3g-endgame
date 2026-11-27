/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfSrv {
    void *owner;
    char pad4[0x0c - 4];
    void *timerSema;
    char pad10[0x20 - 0x10];
    void *processSema;
    char pad24[0x3c - 0x24];
    void *mutex;
    char pad40[0x44 - 0x40];
    char callTimer[0xa4 - 0x44];
    int callPending;
    int callId;
    char padAc[0xc0 - 0xac];
    void *grc;
    char padC4[0x5c4 - 0xc4];
    int connectPending;
    char connectTimer[0x5d4 - 0x5c8];
    const char *testService;
    const char *testAddr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Timer_Running(void *timer) __asm__("FUN_08104e80");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
int GRemoteCtrl_CallTimeout(void *grc, int a, int b) __asm__("FUN_0810742c");
void *RemoteCtrl_GetGcfStruct(struct GcfSrv *c, const char *name) __asm__("FUN_080fd19c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct GcfSrv *c, void *gcf) __asm__("FUN_080fd3e0");
int sRemoteCtrl_SendGcfSrvMsg(struct GcfSrv *c) __asm__("FUN_080fd2bc");
int sRemoteCtrl_TimerThread(struct GcfSrv *c) __asm__("FUN_080fe9f8");

extern const char name_gapServiceConnect[] __asm__("s_082eb120");
extern const char str_device[] __asm__("s_082ed750");
extern const char str_RcCtrl[] __asm__("s_082ed758");
extern const char str_instance[] __asm__("s_082ed760");
extern const char str_REMOTE1[] __asm__("s_082ed76c");
extern const char str_address[] __asm__("s_082ed7ac");
extern const char str_service[] __asm__("s_082ed800");
extern const char msg_ttSemaTryWait[] __asm__("s_082ed5b0");
extern const char msg_cbMissing[] __asm__("s_082ed5f0");
extern const char msg_cbBanner[] __asm__("s_082ed64c");
extern const char msg_cbAutoStart[] __asm__("s_082ed690");
extern const char msg_cbFailure[] __asm__("s_082ed6d4");
extern const char msg_cbNoGcf[] __asm__("s_082ed718");
extern const char msg_cbAppend[] __asm__("s_082ed774");
extern const char msg_cbAppendAddr[] __asm__("s_082ed7b4");
extern const char msg_cbAppendService[] __asm__("s_082ed808");
extern const char msg_cbSend[] __asm__("s_082ed854");
extern const char msg_ttMutexWait[] __asm__("s_082ed890");
extern const char msg_ttTimeout[] __asm__("s_082ed8cc");
extern const char msg_ttMutexSignal[] __asm__("s_082ed91c");
extern const char msg_ttSemaSignal[] __asm__("s_082ed95c");

static void sRemoteCtrl_ConnectBthsTestSuite(struct GcfSrv *c)
{
    void *gcf;

    if (c == 0)
        return;
    if (c->testService == 0 || c->testAddr == 0) {
        CDispatcher_SendError2Router(c->owner, msg_cbMissing);
        return;
    }
    CDispatcher_SendError2Router(c->owner, msg_cbBanner);
    CDispatcher_SendError2Router(c->owner, msg_cbAutoStart);
    CDispatcher_SendError2Router(c->owner, msg_cbFailure);
    CDispatcher_SendError2Router(c->owner, msg_cbBanner);
    gcf = RemoteCtrl_GetGcfStruct(c, name_gapServiceConnect);
    if (gcf == 0)
        CDispatcher_SendError2Router(c->owner, msg_cbNoGcf);
    else if (GCFStruct_AppendStringFV(gcf, str_device, str_RcCtrl) != 0
             || GCFStruct_AppendStringFV(gcf, str_instance, str_REMOTE1) != 0)
        CDispatcher_SendError2Router(c->owner, msg_cbAppend);
    else if (GCFStruct_AppendStringFV(gcf, str_address, c->testAddr) != 0)
        CDispatcher_SendError2Router(c->owner, msg_cbAppendAddr);
    else if (GCFStruct_AppendStringFV(gcf, str_service, c->testService) != 0)
        CDispatcher_SendError2Router(c->owner, msg_cbAppendService);
    else if (RemoteCtrl_SendGcfMsg(c, gcf) == 0)
        CDispatcher_SendError2Router(c->owner, msg_cbSend);
}

int sRemoteCtrl_TimerThread(struct GcfSrv *c)
{
    int failed = 0;
    int rc;
    int send;
    char buf[200];

    if (c == 0) {
        failed = 1;
    } else {
        do {
            rc = StarRec_PAL_SemaTryWait(c->timerSema);
            if (rc == 0)
                continue;
            if (rc != 1) {
                if (c != 0)
                    CDispatcher_SendError2Router(c->owner, msg_ttSemaTryWait);
                failed = 1;
                continue;
            }
            if (c->connectPending != 0 && Timer_Running(c->connectTimer) == 0) {
                c->connectPending = 0;
                Timer_Start(c->connectTimer, 0);
                sRemoteCtrl_ConnectBthsTestSuite(c);
            }
            if (StarRec_PAL_MutexWait(c->mutex) != 0) {
                if (c != 0)
                    CDispatcher_SendError2Router(c->owner, msg_ttMutexWait);
                failed = 1;
            } else {
                send = 0;
                if (c->callPending != 0 && Timer_Running(c->callTimer) == 0) {
                    StarRec_PAL_sprintf(buf, msg_ttTimeout, c->callId);
                    if (c != 0)
                        CDispatcher_SendWarning2Router(c->owner, buf);
                    Timer_Start(c->callTimer, 0);
                    GRemoteCtrl_CallTimeout(c->grc, 0, 0);
                    c->callPending = 0;
                    send = 1;
                }
                if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_ttMutexSignal);
                    failed = 1;
                }
                if (send != 0)
                    sRemoteCtrl_SendGcfSrvMsg(c);
            }
            if (StarRec_PAL_SemaSignal(c->processSema) != 0) {
                if (c != 0)
                    CDispatcher_SendError2Router(c->owner, msg_ttSemaSignal);
                failed = 1;
            } else {
                StarRec_PAL_msleep(100);
            }
        } while (rc != 0 && !failed);
    }
    return failed;
}
