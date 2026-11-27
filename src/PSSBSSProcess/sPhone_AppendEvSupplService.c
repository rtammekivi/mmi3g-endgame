/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneSsEvent {
    char pad00[0x14];
    unsigned int type;
    unsigned int action;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvSupplService(void *gcf, struct PhoneSsEvent *ev) __asm__("FUN_081379f4");

extern const char ssa_unknown[] __asm__("s_0832df1c");
extern const char ssa_query[] __asm__("s_0831b374");
extern const char ssa_activate[] __asm__("s_0831b340");
extern const char ssa_deactivate[] __asm__("s_0831b358");
extern const char ssa_erase[] __asm__("s_08329738");
extern const char ssa_register[] __asm__("s_08329720");
extern const char ssa_suppress[] __asm__("s_0832df34");
extern const char ssa_invoke[] __asm__("s_0832df4c");
extern const char sst_notAllowed[] __asm__("s_0832df64");
extern const char sst_imei[] __asm__("s_0832df84");
extern const char sst_changePin[] __asm__("s_0832df9c");
extern const char sst_changePin2[] __asm__("s_0832dfb8");
extern const char sst_unblockingPin[] __asm__("s_0832dfd8");
extern const char sst_unblockingPin2[] __asm__("s_0832dff8");
extern const char sst_masterPhoneCode[] __asm__("s_0832e01c");
extern const char sst_netPassword[] __asm__("s_0832e040");
extern const char sst_clip[] __asm__("s_0832e060");
extern const char sst_clir[] __asm__("s_0832e078");
extern const char sst_waiting[] __asm__("s_0832e090");
extern const char sst_colp[] __asm__("s_0832e0ac");
extern const char sst_colr[] __asm__("s_0832e0c4");
extern const char sst_forwardCfu[] __asm__("s_0832e0dc");
extern const char sst_forwardCfBusy[] __asm__("s_0832e0fc");
extern const char sst_forwardCfNoReply[] __asm__("s_0832e120");
extern const char sst_forwardCfNoReach[] __asm__("s_0832e148");
extern const char sst_forwardCfAll[] __asm__("s_0832e170");
extern const char sst_forwardCfAllCond[] __asm__("s_0832e190");
extern const char sst_barrBaoc[] __asm__("s_0832e1b8");
extern const char sst_barrBaoic[] __asm__("s_0832e1d4");
extern const char sst_barrBaoicExcHome[] __asm__("s_0832e1f0");
extern const char sst_barrBaic[] __asm__("s_0832e218");
extern const char sst_barrBaicRoam[] __asm__("s_0832e234");
extern const char sst_barrAll[] __asm__("s_0832e254");
extern const char sst_barrAllOut[] __asm__("s_0832e270");
extern const char sst_barrAllInc[] __asm__("s_0832e290");
extern const char sst_unstructured[] __asm__("s_0832e2b0");
extern const char id_state[] __asm__("s_0831cefc");
extern const char id_action[] __asm__("s_0831b068");

int sPhone_AppendEvSupplService(void *gcf, struct PhoneSsEvent *ev)
{
    int ret = 0;
    const char *a;
    const char *t;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        switch (ev->action) {
        case 2:
            a = ssa_query;
            break;
        case 1:
            a = ssa_activate;
            break;
        case 0:
            a = ssa_deactivate;
            break;
        case 4:
            a = ssa_erase;
            break;
        case 3:
            a = ssa_register;
            break;
        case 5:
            a = ssa_suppress;
            break;
        case 6:
            a = ssa_invoke;
            break;
        default:
            a = ssa_unknown;
        }
        switch (ev->type) {
        case 0:
            t = sst_notAllowed;
            break;
        case 2:
            t = sst_imei;
            break;
        case 3:
            t = sst_changePin;
            break;
        case 4:
            t = sst_changePin2;
            break;
        case 5:
            t = sst_unblockingPin;
            break;
        case 6:
            t = sst_unblockingPin2;
            break;
        case 7:
            t = sst_masterPhoneCode;
            break;
        case 8:
            t = sst_netPassword;
            break;
        case 9:
            t = sst_clip;
            break;
        case 10:
            t = sst_clir;
            break;
        case 11:
            t = sst_waiting;
            break;
        case 12:
            t = sst_colp;
            break;
        case 13:
            t = sst_colr;
            break;
        case 14:
            t = sst_forwardCfu;
            break;
        case 15:
            t = sst_forwardCfBusy;
            break;
        case 16:
            t = sst_forwardCfNoReply;
            break;
        case 17:
            t = sst_forwardCfNoReach;
            break;
        case 18:
            t = sst_forwardCfAll;
            break;
        case 19:
            t = sst_forwardCfAllCond;
            break;
        case 20:
            t = sst_barrBaoc;
            break;
        case 21:
            t = sst_barrBaoic;
            break;
        case 22:
            t = sst_barrBaoicExcHome;
            break;
        case 23:
            t = sst_barrBaic;
            break;
        case 24:
            t = sst_barrBaicRoam;
            break;
        case 25:
            t = sst_barrAll;
            break;
        case 26:
            t = sst_barrAllOut;
            break;
        case 27:
            t = sst_barrAllInc;
            break;
        default:
            t = sst_unstructured;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_state, t) != 0
            || GCFStruct_AppendIdentFV(gcf, id_action, a) != 0)
            ret = 1;
    }
    return ret;
}
