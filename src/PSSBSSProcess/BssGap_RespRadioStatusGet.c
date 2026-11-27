/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RadioEntry {
    char addr[18];
    unsigned char role;
    char pad;
    signed char rssi;
    signed char txPwr;
    unsigned char quality;
};

struct BssGap {
    void *owner;
    char pad04[0x5c0 - 0x4];
    void *radioCall;
    void *radioTimer;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_TIMEOUT[] __asm__("s_0835d98c");
extern const char s_ROLE_MASTER[] __asm__("s_08361184");
extern const char s_ROLE_SLAVE[] __asm__("s_08363034");
extern const char s_ROLE_UNKNOWN[] __asm__("s_08363054");
extern const char s_rr_inval[] __asm__("s_08362dc8");
extern const char s_rr_timer[] __asm__("s_08362df0");
extern const char s_address_list[] __asm__("s_08362e20");
extern const char s_rr_init_addr[] __asm__("s_08362e30");
extern const char s_role_list[] __asm__("s_08362e88");
extern const char s_rr_init_role[] __asm__("s_08362ea0");
extern const char s_quality_list[] __asm__("s_08362f00");
extern const char s_rr_init_quality[] __asm__("s_08362f14");
extern const char s_rssi_list[] __asm__("s_08362f70");
extern const char s_rr_init_rssi[] __asm__("s_08362f7c");
extern const char s_txpwr_list[] __asm__("s_08362fd0");
extern const char s_rr_init_txpwr[] __asm__("s_08362fdc");
extern const char s_rr_app_addr[] __asm__("s_08363074");
extern const char s_rr_app_role[] __asm__("s_083630c4");
extern const char s_rr_app_quality[] __asm__("s_0836311c");
extern const char s_rr_app_rssi[] __asm__("s_0836316c");
extern const char s_rr_app_txpwr[] __asm__("s_083631b4");
extern const char s_rr_fv_addr[] __asm__("s_08363200");
extern const char s_rr_fv_role[] __asm__("s_08363254");
extern const char s_rr_fv_quality[] __asm__("s_083632b0");
extern const char s_rr_fv_rssi[] __asm__("s_0836330c");
extern const char s_rr_fv_txpwr[] __asm__("s_08363360");
extern const char s_rr_common[] __asm__("s_083633b4");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int BssGap_RespCommon(void **call, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespRadioStatusGet(const char *error, int num, struct RadioEntry *e) __asm__("FUN_081adc48");

int BssGap_RespRadioStatusGet(const char *error, int num, struct RadioEntry *e)
{
    int ok = 0;
    void *addrs = 0;
    void *roles = 0;
    void *quality = 0;
    void *rssi = 0;
    void *txPwr = 0;
    const char *role;
    int i;

    if (bssgap.radioCall == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_inval);
    else if (StarRec_PAL_strcmp(error, s_GAP_ERROR_TIMEOUT) != 0 && BSS_StopTimer(bssgap.radioTimer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_timer);
    else if (GCFStruct_InitListFV(&addrs, s_address_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_init_addr);
    else if (GCFStruct_InitListFV(&roles, s_role_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_init_role);
    else if (GCFStruct_InitListFV(&quality, s_quality_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_init_quality);
    else if (GCFStruct_InitListFV(&rssi, s_rssi_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_init_rssi);
    else if (GCFStruct_InitListFV(&txPwr, s_txpwr_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_init_txpwr);
    else {
        for (i = 0; i < num; i++) {
            if (e[i].role == 0)
                role = s_ROLE_MASTER;
            else if (e[i].role == 1)
                role = s_ROLE_SLAVE;
            else
                role = s_ROLE_UNKNOWN;
            if (StringList_Append(addrs, e[i].addr) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_rr_app_addr);
            else if (GCFStruct_AppendIdentListFV(roles, role) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_rr_app_role);
            else if (GCFStruct_AppendIntListFV(quality, e[i].quality) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_rr_app_quality);
            else if (GCFStruct_AppendIntListFV(rssi, e[i].rssi) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_rr_app_rssi);
            else if (GCFStruct_AppendIntListFV(txPwr, e[i].txPwr) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_rr_app_txpwr);
        }
        if (GCFStruct_AppendFV(bssgap.radioCall, addrs) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rr_fv_addr);
        else if (GCFStruct_AppendFV(bssgap.radioCall, roles) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rr_fv_role);
        else if (GCFStruct_AppendFV(bssgap.radioCall, quality) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rr_fv_quality);
        else if (GCFStruct_AppendFV(bssgap.radioCall, rssi) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rr_fv_rssi);
        else if (GCFStruct_AppendFV(bssgap.radioCall, txPwr) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rr_fv_txpwr);
        else if (BssGap_RespCommon(&bssgap.radioCall, error) == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_rr_common);
        else
            ok = 1;
    }
    return ok;
}
