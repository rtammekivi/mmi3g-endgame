/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DAState {
    int opened;
    int protocol;
    int service;
    int phase;
    char pad10[0x20 - 0x10];
    int mode;
};

struct DASync {
    char pad0[56];
    int pendingCmd;
    void *pendingReq;
    int pendingArg;
};

struct DataAccess {
    void *owner;
    char pad04[0x60 - 0x04];
    int target;
    char pad64[0xbc - 0x64];
    struct DAState state;
    char pade0[0x15c - 0xe0];
    struct DASync *sync;
    char pad160[0x280 - 0x160];
    char devData[0x2b4 - 0x280];
    int *pbEntry;
};

struct DSEvent {
    int type;
    unsigned short code;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int DataAccess_DeviceData_PDIPropertyEvent(struct DataAccess *m, void *data, int a, int b) __asm__("FUN_080bc214");
int DataAccess_Phonebook_PDIPropertyEvent(struct DataAccess *m, void *data, int a, int b) __asm__("FUN_080bc34c");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char s_NOT_SUPPORTED[] __asm__("s_082d6158");
extern const char msg_noInstance[] __asm__("s_082d7040");
extern const char msg_badService[] __asm__("s_082d7080");
extern const char msg_noSyncObject[] __asm__("s_082d70a4");
extern const char fmt_event[] __asm__("s_082d70d0");
extern const char msg_devDataFailed[] __asm__("s_082d7108");
extern const char msg_pbFailed[] __asm__("s_082d7154");
extern const char msg_respFailed[] __asm__("s_082d71a4");

void dsCallback(struct DSEvent *evt, struct DataAccess *m) __asm__("FUN_080b85a4");

void dsCallback(struct DSEvent *evt, struct DataAccess *m)
{
    register int ret __asm__("r10") = 0;
    const char *str = s_OK;
    char buf[100];
    unsigned int code;

    if (m != 0 && m->owner != 0) {
        if (m->state.opened != 1)
            CDispatcher_SendError2Router(m->owner, msg_noInstance);
        else if (m->state.mode != 5)
            CDispatcher_SendError2Router(m->owner, msg_badService);
        else if (m->sync == 0)
            CDispatcher_SendError2Router(m->owner, msg_noSyncObject);
        else {
            if (evt->type == 1)
                code = evt->code;
            else
                code = 200;
            __asm__ ("" : "+r"(code));
            ret = 1;
            StarRec_PAL_sprintf(buf, fmt_event, evt->type, code);
            CDispatcher_SendInfo2Router(m->owner, buf);
            __asm__ ("" : "+r"(ret));
            str = s_NOT_SUPPORTED;
            switch (evt->type) {
            case 0:
                if (m->target == 1) {
                    if (DataAccess_DeviceData_PDIPropertyEvent(m, m->devData, 2, 38) != 0)
                        CDispatcher_SendError2Router(m->owner, msg_devDataFailed);
                } else if (m->pbEntry != 0) {
                    *m->pbEntry = 2;
                    if (DataAccess_Phonebook_PDIPropertyEvent(m, m->pbEntry, 2, 38) != 0)
                        CDispatcher_SendError2Router(m->owner, msg_pbFailed);
                    StarRec_PAL_memset(m->pbEntry, 0, 0x794);
                }
                str = s_OK;
                ret = 1;
                break;
            case 1:
                break;
            case 2:
                str = s_ABORTED;
                ret = 1;
                break;
            default:
                str = s_SYSTEM_ERROR;
                ret = 1;
                break;
            }
            m->state.phase = 11;
        }
    }
    if (ret == 1 && m->sync->pendingReq != 0) {
        if (DataAccess_SendGCFResp(m, m->sync->pendingReq, key_result, str) != 0)
            CDispatcher_SendError2Router(m->owner, msg_respFailed);
        else
            m->sync->pendingReq = 0;
        m->sync->pendingCmd = 0xff;
        m->sync->pendingReq = 0;
        m->sync->pendingArg = 0;
    }
    __asm__ ("" : : "r"(ret));
}
