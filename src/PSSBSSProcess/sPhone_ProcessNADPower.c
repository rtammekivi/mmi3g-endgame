/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct PhoneEvent {
    char pad00[0x14];
    union { int v; } value;
    char pad18[0x90 - 0x18];
};

struct sPhone {
    void *owner;
    char pad04[0xc70 - 0x04];
    void *sysCallMgr;
    char padc74[0xeec - 0xc74];
    const char *dstAddr;
    char padef0[0xf90 - 0xef0];
    void *eventMgr;
    char padf94[0xfe8 - 0xf94];
    int nadPower;
    char padfec[0xff0 - 0xfec];
    int nadState;
    int powerState;
    char padff8[0x100c - 0xff8];
    int timer;
    int timerArg;
    void *powerReq;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int Timer_Stop(int timer, int arg) __asm__("FUN_0804855c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sPhone_AppendEvPowerState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137690");
int sPhone_AppendNadPower(void *gcf, struct sPhone *p) __asm__("FUN_08137720");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_ProcessNADPower(void *h, void *gcf) __asm__("FUN_0813c9e4");

extern const char msg_invalid[] __asm__("s_08332990");
extern const char id_powerState[] __asm__("s_0831cc68");
extern const char msg_getIdent[] __asm__("s_083329c0");
extern const char pwr_undefined[] __asm__("s_08332a04");
extern const char pwr_check[] __asm__("s_08332a10");
extern const char pwr_off[] __asm__("d_08317e8c");
extern const char pwr_on[] __asm__("d_08317e90");
extern const char id_result[] __asm__("s_08318674");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_sendResp[] __asm__("s_08332a18");
extern const char ev_powerState[] __asm__("s_083176c8");
extern const char msg_eventSend[] __asm__("s_08326f64");
extern const char msg_dumpInit[] __asm__("s_08332a50");
extern const char addr_ioDump[] __asm__("s_08332a80");
extern const char msg_dumpAddr[] __asm__("s_08332a94");
extern const char msg_dumpCallId[] __asm__("s_08332acc");
extern const char msg_dumpSend[] __asm__("s_08332b08");
extern const char msg_nadSend[] __asm__("s_08332b4c");
extern const char ev_nadPower[] __asm__("s_0832199c");

static int sPhone_GetNADIODump(struct sPhone *p)
{
    int fail = 0;
    struct GCFStruct *gcf = 0;

    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_dumpInit);
        fail = 1;
    } else if (GCFStruct_AddGCFAddr(&gcf->dst, addr_ioDump) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_dumpAddr);
        fail = 1;
    } else if (GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_dumpAddr);
        fail = 1;
    } else if (SysCallMgr_GetNextCallId(p->sysCallMgr, &gcf->seq) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_dumpCallId);
        fail = 1;
    } else {
        gcf->type = 1;
        if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_dumpSend);
            fail = 1;
        }
    }
    if (fail != 0 && gcf != 0) {
        internStarRec_PAL_free(gcf);
        gcf = 0;
    }
    return fail;
}

int sPhone_ProcessNADPower(void *h, void *gcf)
{
    struct sPhone *p;
    int err = 0;
    int dump = 0;
    struct PhoneEvent ev;
    const char *state = 0;
    int r;

    if (h == 0)
        err = 1;
    else if (p = h, gcf == 0) {
        CDispatcher_SendError2Router(p->owner, msg_invalid);
        err = 1;
    } else if (GCFStruct_GetIdentifier(gcf, id_powerState, &state) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_getIdent);
        err = 1;
    } else {
        if (StarRec_PAL_strcmp(state, pwr_undefined) == 0)
            p->nadPower = 0;
        else if (StarRec_PAL_strcmp(state, pwr_check) == 0)
            p->nadPower = 1;
        else if (StarRec_PAL_strcmp(state, pwr_off) == 0) {
            if ((unsigned int)(p->nadState - 4) <= 1 || p->powerState == 2 || p->nadPower == 1
                || p->nadPower == 0 || p->powerState == 3) {
                if (p->powerState == 2 && p->powerReq != 0) {
                    Timer_Stop(p->timer, p->timerArg);
                    if (sPhone_SendGCFResp(p, p->powerReq, id_result, res_ok) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(p->owner, msg_sendResp);
                    }
                    p->powerReq = 0;
                }
                p->nadPower = 2;
                p->powerState = 3;
                ev.value.v = 3;
                r = EventMgr_Send(p->eventMgr, ev_powerState, &ev, sPhone_AppendEvPowerState);
                if (r != 0 && r != 3) {
                    CDispatcher_SendError2Router(p->owner, msg_eventSend);
                    err = 1;
                }
            } else {
                dump = 1;
                p->nadPower = 4;
                if ((r = sPhone_GetNADIODump(p)) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_nadSend);
                    err = 1;
                }
            }
        } else if (StarRec_PAL_strcmp(state, pwr_on) == 0)
            p->nadPower = 3;
        else
            p->nadPower = 0;
        if (dump == 0) {
            r = EventMgr_Send(p->eventMgr, ev_nadPower, p, sPhone_AppendNadPower);
            if (r != 0 && r != 3) {
                CDispatcher_SendError2Router(p->owner, msg_nadSend);
                err = 1;
            }
        }
    }
    return err;
}
