/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=13 */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    void *cfg;
    char pad08[0x14 - 0x08];
    int opened;
    char pad18[0x1c - 0x18];
    int hciOpened;
    int gapUsed;
    char pad24[0x3c - 0x24];
    void *codecMgr;
    int resetOngoing;
    char pad44[0x5c - 0x44];
    struct BssMsg msg;
    void *openReq;
    void *openTimer;
    struct BssMsg closeMsg;
    void *closeReq;
    char pad78[0x5ec - 0x78];
    struct BssMsg hciMsg;
    struct BssGapCall hci;
    int hciOpcode;
    unsigned char hciLen;
    unsigned char hciData[1];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern struct BssGapCall hci_call __asm__("d_083b8548");
extern const char s_empty[] __asm__("d_0835fa78");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_CODEC_HEX[] __asm__("s_0835b178");
extern const char s_inval_comp[] __asm__("s_08367dbc");
extern const char s_inval_call[] __asm__("s_08367df0");
extern const char s_busy[] __asm__("s_08367e24");
extern const char s_reset[] __asm__("s_08367e58");
extern const char s_hci_command[] __asm__("s_08367ea0");
extern const char s_getstring[] __asm__("s_08367eac");
extern const char s_name_long[] __asm__("s_08367ee4");
extern const char s_after_gap[] __asm__("s_08367f0c");
extern const char s_create[] __asm__("s_08367f50");
extern const char s_BSS_HCICommand[] __asm__("s_08367f84");
extern const char s_undefined[] __asm__("s_08367f94");
extern const char s_BSSOpen[] __asm__("s_08367fc8");
extern const char s_open_hci[] __asm__("s_08367fd0");
extern const char s_open[] __asm__("s_0836801c");
extern const char s_BSSClose[] __asm__("s_0836804c");
extern const char s_open_busy[] __asm__("s_08368058");
extern const char s_close_busy[] __asm__("s_08368090");
extern const char s_closed[] __asm__("s_083680c8");
extern const char s_close_hci[] __asm__("s_083680f4");
extern const char s_short[] __asm__("s_08368138");
extern const char s_long[] __asm__("s_08368168");
extern const char s_decode[] __asm__("s_08368198");
extern const char s_sendmsg[] __asm__("s_083681d0");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int ConfigMgr_GetValueString(void *cfg, const char *section, const char *key, char **value, unsigned int *len) __asm__("FUN_08048054");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, int *outLen) __asm__("FUN_08047a34");
unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BSS_CreateResp(void *req, void **call, void (*cb)(struct BssGap *g), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
void BssGap_ExecHCIOpen(struct BssMsg *m) __asm__("FUN_081b13b8");
void BssGap_TimeoutHCIOpen(struct BssGap *g) __asm__("FUN_081b148c");
void BssGap_ExecHCIClose(struct BssMsg *m) __asm__("FUN_081b14ec");
void BssGap_TimeoutHCIClose(struct BssGap *g) __asm__("FUN_081b1574");
void BssGap_TimeoutSendHCICommand(struct BssGap *g) __asm__("FUN_081b15ec");
void BssGap_ExecSendHCICommand(struct BssMsg *m) __asm__("FUN_081b1628");
void BssGap_BusySendHCICommand(void *req) __asm__("FUN_081b16dc");
int BssGap_RespSendHCICommand(const char *error, void *data) __asm__("FUN_081b12ec");

int BssGap_CallSendHCICommandCB(struct BssGap *g, void *req) __asm__("FUN_081b1760");

int BssGap_CallSendHCICommandCB(struct BssGap *g, void *req)
{
    unsigned char buf[252];
    char *name;
    unsigned int valueLen;
    char *value;
    int len;

    buf[0] = s_empty[0];
    memset(buf + 1, 0, sizeof buf - 1);
    name = 0;
    value = 0;
    valueLen = 0;
    len = sizeof buf - 1;
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->hci.call != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusySendHCICommand(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_reset);
        BssGap_BusySendHCICommand(req);
    } else if (GCFStruct_GetString(req, s_hci_command, &name) != 0) {
        CDispatcher_SendError2Router(g->owner, s_getstring);
        BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
    } else if (StarRec_PAL_strlen(name) > 248) {
        CDispatcher_SendError2Router(g->owner, s_name_long);
        BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
    } else if (g->gapUsed == 1) {
        CDispatcher_SendError2Router(g->owner, s_after_gap);
        if (BSS_CreateResp(req, &bssgap.hci.call, BssGap_TimeoutSendHCICommand, g, 10, &bssgap.hci.timer) == 0)
            CDispatcher_SendError2Router(g->owner, s_create);
        BssGap_RespSendHCICommand(s_GAP_ERROR_STATE, 0);
    } else if (ConfigMgr_GetValueString(g->cfg, s_BSS_HCICommand, name, &value, &valueLen) != 0) {
        CDispatcher_SendError2Router(g->owner, s_undefined);
        if (BSS_CreateResp(req, &bssgap.hci.call, BssGap_TimeoutSendHCICommand, g, 10, &bssgap.hci.timer) == 0)
            CDispatcher_SendError2Router(g->owner, s_create);
        BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
    } else if (StarRec_PAL_strcmp(name, s_BSSOpen) == 0) {
        if (g->openReq != 0) {
            CDispatcher_SendInfo2Router(g->owner, s_open_busy);
            BssGap_BusySendHCICommand(req);
        } else if (g->closeReq != 0) {
            CDispatcher_SendInfo2Router(g->owner, s_close_busy);
            BssGap_BusySendHCICommand(req);
        } else if (BSS_CreateResp(req, &bssgap.hci.call, BssGap_TimeoutHCIOpen, g, 30, &bssgap.hci.timer) == 0)
            CDispatcher_SendError2Router(g->owner, s_create);
        else if (g->opened != 0) {
            if (g->hciOpened == 1) {
                CDispatcher_SendInfo2Router(g->owner, s_open_hci);
                BssGap_RespSendHCICommand(s_GAP_ERROR_NONE, 0);
            } else {
                CDispatcher_SendError2Router(g->owner, s_open);
                BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
            }
        } else {
            g->msg.fn = BssGap_ExecHCIOpen;
            g->msg.arg = g;
            if (BSS_SendMsg(&g->msg) == 0) {
                CDispatcher_SendError2Router(g->owner, s_sendmsg);
                BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
            }
        }
    } else if (StarRec_PAL_strcmp(name, s_BSSClose) == 0) {
        if (g->openReq != 0) {
            CDispatcher_SendInfo2Router(g->owner, s_open_busy);
            BssGap_BusySendHCICommand(req);
        } else if (g->closeReq != 0) {
            CDispatcher_SendInfo2Router(g->owner, s_close_busy);
            BssGap_BusySendHCICommand(req);
        } else if (BSS_CreateResp(req, &hci_call.call, BssGap_TimeoutHCIClose, g, 30, &hci_call.timer) == 0)
            CDispatcher_SendError2Router(g->owner, s_create);
        else if (g->opened == 0) {
            CDispatcher_SendError2Router(g->owner, s_closed);
            BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
        } else if (g->hciOpened != 1) {
            CDispatcher_SendError2Router(g->owner, s_close_hci);
            BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
        } else {
            g->closeMsg.fn = BssGap_ExecHCIClose;
            g->closeMsg.arg = g;
            if (BSS_SendMsg(&g->closeMsg) == 0) {
                CDispatcher_SendError2Router(g->owner, s_sendmsg);
                BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
            }
        }
    } else if (BSS_CreateResp(req, &bssgap.hci.call, BssGap_TimeoutSendHCICommand, g, 10, &bssgap.hci.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else {
        register unsigned int _off __asm__("r0") = sizeof buf + sizeof name;
        unsigned int _vl = *(unsigned int *)((char *)buf + _off);
        if (_vl <= 5) {
            CDispatcher_SendError2Router(g->owner, s_short);
            BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
        } else if (_vl > 502) {
            CDispatcher_SendError2Router(g->owner, s_long);
            BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
        } else if (StarRec_StrCodecMgrDecode(g->codecMgr, s_CODEC_HEX, value, StarRec_PAL_strlen(value), buf, &len) != 0) {
            CDispatcher_SendError2Router(g->owner, s_decode);
            BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
        } else {
            bssgap.hciOpcode = le16_get(buf);
            bssgap.hciLen = buf[2];
            if (buf[2] != 0)
                StarRec_PAL_memcpy(bssgap.hciData, buf + 3, buf[2]);
            bssgap.hciMsg.arg = g;
            bssgap.hciMsg.fn = BssGap_ExecSendHCICommand;
            if (BSS_SendMsg(&bssgap.hciMsg) == 0) {
                CDispatcher_SendError2Router(g->owner, s_sendmsg);
                BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
            }
        }
    }
    BSS_Unlock();
    return 0;
}
