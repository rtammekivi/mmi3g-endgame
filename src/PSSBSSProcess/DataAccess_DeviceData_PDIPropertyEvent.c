/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[56 - 4];
    void *eventDest;
    char pad3c[100 - 60];
    unsigned char keyEnabled[160 - 100];
    void *eventMgr;
    char pada4[0x1b4 - 0xa4];
    void *pdiParser;
    char pad1b8[0x280 - 0x1b8];
    char pdiResponse[1];
};

struct DA_devDataEvt {
    struct DataAccess *m;
    const char *data;
    const char *typeStr;
    const char *keyStr;
    unsigned int type;
    unsigned int key;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int VCardToken_toStr(int v, const char **out) __asm__("FUN_080626fc");
int VCardProperty_toStr(int v, const char **out) __asm__("FUN_08062718");
int sPDIPropertyEventComposeFunc(void *gcf, void *data) __asm__("FUN_080bc69c");

extern const char msg_noEventDest[] __asm__("s_082dcbd0");
extern const char msg_badType[] __asm__("s_082dcc18");
extern const char msg_badKey[] __asm__("s_082dcc5c");
extern const char msg_noParser[] __asm__("s_082dcca0");
extern const char msg_noResponse[] __asm__("s_082dccec");
extern const char msg_typeString[] __asm__("s_082dcd34");
extern const char msg_keyString[] __asm__("s_082dcd94");
extern const char str_evDeviceData[] __asm__("s_082dcdf4");
extern const char msg_sendFailed[] __asm__("s_082dce10");

int DataAccess_DeviceData_PDIPropertyEvent(struct DataAccess *m, void *data, unsigned int type, unsigned int key)
    __asm__("FUN_080bc214");

int DataAccess_DeviceData_PDIPropertyEvent(struct DataAccess *m, void *data, unsigned int type, unsigned int key)
{
    int ret = 0;
    const char *typeStr = 0;
    const char *keyStr = 0;
    struct DA_devDataEvt evt;
    int r;

    if (m == 0 || m->owner == 0)
        ret = 1;
    else if (m->eventDest == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEventDest);
    } else if (type > 3) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (key > 40) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badKey);
    } else if (m->pdiParser == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noParser);
    } else if (m->pdiResponse == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noResponse);
    } else if (VCardToken_toStr(type, &typeStr) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_typeString);
    } else if (VCardProperty_toStr(key, &keyStr) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_keyString);
    } else if (m->keyEnabled[key] != 0) {
        evt.m = m;
        evt.data = data;
        evt.typeStr = typeStr;
        evt.keyStr = keyStr;
        evt.type = type;
        evt.key = key;
        r = EventMgr_Send(m->eventMgr, str_evDeviceData, &evt, sPDIPropertyEventComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
