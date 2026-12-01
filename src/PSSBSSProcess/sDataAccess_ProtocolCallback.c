/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_Phone {
    int vendor;
    long model;
    long version;
};

struct DAState {
    int opened;
    int protocol;
    int f08;
    int f0c;
    struct DA_Phone phone;
    int f1c;
    int mode;
    int f24;
    char *buf;
    int entry;
    int count;
};

struct DA_IrmcState {
    char pad0[8];
    int active;
};

struct DA_FbusState {
    char pad0[4];
    int active;
};

struct DataAccess {
    void *owner;
    char pad04[0x08 - 0x04];
    int protocol;
    char pad0c[0xa4 - 0x0c];
    int pendingCmd;
    void *pendingReq;
    int pendingArg;
    int abortCmd;
    void *abortReq;
    int abortArg;
    struct DAState state;
    char pad0f0[0x110 - 0xf0];
    const char *irmcAbortName;
    char pad114[0x11c - 0x114];
    const char *fbusAbortName;
    char pad120[0x148 - 0x120];
    struct DA_IrmcState *irmc;
    struct DA_FbusState *fbus;
};

struct DA_ProtoData {
    int a;
    unsigned int b;
    int c;
};

struct DA_ProtoEvent {
    int type;
    int subtype;
    struct DA_ProtoData data;
};

struct ProtocolCmd {
    int cmd;
    int arg[4];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
int Protocol_write(int protocol, struct ProtocolCmd *cmd) __asm__("FUN_080ae710");
int DataAccess_Handle_PBEntryEvent(struct DataAccess *da, int type, char *entry, int index, int arg)
    __asm__("FUN_08069a7c");
int PhoneVendor_toStr(int v, const char **out) __asm__("FUN_08062600");
int PhoneModel_toStr(int v, const char **out) __asm__("FUN_0806261c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int DataAccess_BssServiceReadAbort_SendCall(struct DataAccess *da, const char *pSysCallName) __asm__("FUN_080baeb8");
int DataAccess_BssIrmcAbort_SendCall(struct DataAccess *da, const char *pSysCallName) __asm__("FUN_080bb5bc");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");

extern const char key_result[] __asm__("s_082664bc");
extern const char s_OK[] __asm__("s_082664c4");
extern const char s_PARAMETER_ERROR[] __asm__("s_082664d4");
extern const char msg_badCbParam[] __asm__("s_082664f0");
extern const char s_SYSTEM_ERROR[] __asm__("s_0826652c");
extern const char msg_badData[] __asm__("s_08266544");
extern const char msg_continueFailed[] __asm__("s_08266588");
extern const char msg_badResp[] __asm__("s_082665e4");
extern const char msg_vendorFailed[] __asm__("s_08266630");
extern const char id_vendor[] __asm__("s_0826668c");
extern const char msg_appendVendorFailed[] __asm__("s_08266694");
extern const char msg_modelFailed[] __asm__("s_082666f4");
extern const char id_model[] __asm__("s_08266750");
extern const char msg_appendModelFailed[] __asm__("s_08266758");
extern const char id_version[] __asm__("s_082667b8");
extern const char msg_appendVersionFailed[] __asm__("s_082667c0");
extern const char msg_prepareFailed[] __asm__("s_0826681c");
extern const char msg_entryFailed[] __asm__("s_0826686c");
extern const char msg_fbusAbortFailed[] __asm__("s_082668c4");
extern const char s_ABORTED[] __asm__("s_08266924");
extern const char msg_badAbortResp[] __asm__("s_08266938");
extern const char msg_sendFailed[] __asm__("s_08266980");
extern const char msg_irmcAbortFailed[] __asm__("s_082669d0");
extern const char msg_badService[] __asm__("s_08266a28");
extern const char s_NOT_SUPPORTED[] __asm__("s_08266a68");

void sDataAccess_ProtocolCallback(struct DA_ProtoEvent *ev, void *cbParam) __asm__("FUN_08062fa0");

static int sDataAccess_GetPhoneBooks_Continue(struct DataAccess *m)
{
    int ret = 0;
    struct ProtocolCmd cmd;

    if (m->state.buf == 0)
        ret = 1;
    else {
        StarRec_PAL_memset(m->state.buf, 0, 0x19a0);
        cmd.cmd = 5;
        cmd.arg[0] = (int)m->state.buf;
        cmd.arg[1] = 20;
        if (Protocol_write(m->protocol, &cmd) != 0)
            ret = 1;
    }
    return ret;
}

static int sDataAccess_Prepare_GetModel_Result(struct DA_ProtoEvent *ev, struct DataAccess *m, void *resp,
                                               const char **key, const char **value)
{
    int ret = 0;
    const char *str = 0;
    int vendor;
    int model;
    int version;

    if (m == 0 || m->owner == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badResp);
    } else {
        m->state.phone.vendor = ev->data.a;
        m->state.phone.model = ev->data.b;
        m->state.phone.version = ev->data.c;
        switch (ev->data.a) {
        case 1:
            vendor = 1;
            switch (ev->data.b) {
            case 0: model = 10; break;
            case 1: model = 1; break;
            case 3: model = 3; break;
            case 5: model = 4; break;
            case 7: model = 6; break;
            case 8: model = 7; break;
            default: model = 10; break;
            }
            version = ev->data.c;
            break;
        case 2:
            vendor = 2;
            switch (ev->data.b) {
            case 0: model = 31; break;
            case 1: model = 11; break;
            case 2: model = 12; break;
            case 3: model = 13; break;
            case 5: model = 15; break;
            case 7: model = 16; break;
            case 9: model = 17; break;
            case 10: model = 18; break;
            case 11: model = 19; break;
            case 12: model = 20; break;
            case 13: model = 21; break;
            case 14: model = 22; break;
            case 16: model = 23; break;
            case 17: model = 24; break;
            case 19: model = 26; break;
            case 20: model = 27; break;
            case 22: model = 28; break;
            case 23: model = 29; break;
            case 24: model = 30; break;
            default: model = 31; break;
            }
            version = ev->data.c;
            break;
        case 3:
            vendor = 3;
            switch (ev->data.b) {
            case 0: model = 43; break;
            case 1: model = 32; break;
            case 2: model = 33; break;
            case 3: model = 34; break;
            case 4: model = 35; break;
            case 6: model = 36; break;
            case 7: model = 37; break;
            case 9: model = 38; break;
            case 13: model = 39; break;
            case 14: model = 40; break;
            case 16: model = 41; break;
            case 17: model = 42; break;
            default: model = 43; break;
            }
            version = ev->data.c;
            break;
        case 4:
            vendor = 4;
            model = 57;
            switch (ev->data.b) {
            case 0: model = 57; break;
            case 1: model = 44; break;
            case 2: model = 45; break;
            case 3: model = 46; break;
            case 4: model = 47; break;
            case 5: model = 48; break;
            case 6: model = 49; break;
            case 7: model = 50; break;
            case 8: model = 51; break;
            case 9: model = 52; break;
            case 10: model = 53; break;
            case 11: model = 54; break;
            case 12: model = 55; break;
            case 13: model = 56; break;
            }
            version = ev->data.c;
            break;
        case 8:
            vendor = 13;
            switch (ev->data.b) {
            case 0: model = 0; break;
            case 1: model = 75; break;
            case 2: model = 76; break;
            default: model = 0; break;
            }
            version = ev->data.c;
            break;
        case 0:
unknown:
            vendor = 0;
            model = 0;
            version = 0;
            break;
        default:
            goto unknown;
        }
        if (PhoneVendor_toStr(vendor, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_vendorFailed);
        }
        if (GCFStruct_AppendStringFV(resp, id_vendor, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendVendorFailed);
        } else if (PhoneModel_toStr(model, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_modelFailed);
        }
        if (GCFStruct_AppendStringFV(resp, id_model, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendModelFailed);
        } else if (GCFStruct_AppendIntFV(resp, id_version, version) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendVersionFailed);
        }
        *key = key_result;
        *value = s_OK;
        m->state.phone.vendor = ev->data.a;
        m->state.phone.model = ev->data.b;
        m->state.phone.version = ev->data.c;
    }
    return ret;
}

static int sIsNext(int n)
{
    if (n == 0)
        return 0;
    return 1;
}

void sDataAccess_ProtocolCallback(struct DA_ProtoEvent *ev, void *cbParam)
{
    struct DataAccess *m = 0;
    const char *key = key_result;
    void *req = 0;
    const char *value = s_OK;
    int send = 1;
    int has;

    m = cbParam;
    if (m == 0)
        return;
    if (ev == 0) {
        value = s_PARAMETER_ERROR;
        CDispatcher_SendError2Router(m->owner, msg_badCbParam);
        return;
    }
    if (m->pendingReq != 0)
        req = m->pendingReq;
    if (ev->type == 0) {
        m->state.protocol = 4;
        value = s_OK;
    } else if (ev->type == 1) {
        m->state.protocol = 7;
        m->state.f08 = 9;
        value = s_OK;
    } else if (ev->type == 2) {
        if (ev->subtype != 4)
            value = s_SYSTEM_ERROR;
        else {
            int type = sIsNext(m->state.count);
            if (&ev->data != 0) {
                m->state.entry = ev->data.b;
                m->state.count++;
                if (DataAccess_Handle_PBEntryEvent(m, type, m->state.buf + ev->data.a * 0x148, m->state.entry, 0)
                    != 0) {
                    value = s_SYSTEM_ERROR;
                    CDispatcher_SendError2Router(m->owner, msg_entryFailed);
                } else
                    send = 0;
            } else {
                __asm__ ("" : : "r" (type));
                value = s_SYSTEM_ERROR;
                CDispatcher_SendError2Router(m->owner, msg_badData);

            }
        }
    } else if (ev->type == 3) {
        if (ev->subtype != 4)
            value = s_SYSTEM_ERROR;
        else if (sDataAccess_GetPhoneBooks_Continue(m) != 0) {
            value = s_SYSTEM_ERROR;
            CDispatcher_SendError2Router(m->owner, msg_continueFailed);
        } else
            send = 0;
    } else if (ev->type == 4) {
        switch (ev->subtype) {
        case 2:
            if (sDataAccess_Prepare_GetModel_Result(ev, m, req, &key, &value) != 0)
                CDispatcher_SendError2Router(m->owner, msg_prepareFailed);
            else
                send = 1;
            break;
        case 4:
        case 5:
            if (DataAccess_Handle_PBEntryEvent(m, 2, 0, m->state.entry, 0) != 0) {
                value = s_SYSTEM_ERROR;
                CDispatcher_SendError2Router(m->owner, msg_entryFailed);
            } else {
                if (m->state.mode == 1 && m->fbus->active == 1) {
                    if (DataAccess_BssServiceReadAbort_SendCall(m, m->fbusAbortName) != 0)
                        CDispatcher_SendError2Router(m->owner, msg_fbusAbortFailed);
                    send = 1;
                } else
                    send = 1;
                m->state.f0c = 11;
            }
            break;
        case 0:
        case 1:
            value = s_OK;
            break;
        case 9:
            value = s_OK;
            break;
        default:
            value = s_NOT_SUPPORTED;
            break;
        }
    } else if (ev->type == 5)
        value = s_SYSTEM_ERROR;
    else if (ev->type == 6) {
        if (m->state.mode == 1)
            ;
        else if (m->state.mode == 2)
            ;
        else if (m->state.mode == 0)
            value = s_ABORTED;
    } else if (ev->type == 7)
        value = s_NOT_SUPPORTED;
    else if (ev->type == 8) {
        if ((unsigned int)m->state.mode <= 2) {
            if (m->abortReq == 0)
                CDispatcher_SendError2Router(m->owner, msg_badAbortResp);
            else {
                if (DataAccess_SendGCFResp(m, m->abortReq, key_result, s_OK) != 0) {
                    CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                    GCFStruct_FreeGCFStruct(m->abortReq);
                }
                m->abortCmd = 0xff;
                m->abortReq = 0;
                m->abortArg = 0;
            }
            value = s_ABORTED;
            send = 1;
            if (m->state.mode == 0 && m->irmc->active == 1) {
                if (DataAccess_BssIrmcAbort_SendCall(m, m->irmcAbortName) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_irmcAbortFailed);
                send = 0;
            }
        } else
            CDispatcher_SendError2Router(m->owner, msg_badService);
    } else if (ev->type == 9)
        value = s_SYSTEM_ERROR;
    else if (ev->type == 10)
        value = s_SYSTEM_ERROR;
    else if (ev->type == 11)
        value = s_SYSTEM_ERROR;
    else
        value = s_NOT_SUPPORTED;
    has = req != 0;
    if (send & has) {
        if (DataAccess_SendGCFResp(m, req, key, value) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            GCFStruct_FreeGCFStruct(req);
        }
        m->pendingCmd = 0;
        m->pendingReq = 0;
        m->pendingArg = 0;
    }
}
