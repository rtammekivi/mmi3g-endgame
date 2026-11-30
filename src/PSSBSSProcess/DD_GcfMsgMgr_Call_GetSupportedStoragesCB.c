/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad004[0x90 - 0x004];
    char addr[0xe8 - 0x90];
    unsigned int serviceCount;
    char padec[0x42c - 0xec];
    int pbPhone[13];
    int pbSyncml[13];
    int pbPbap[13];
    int pbPbftp[13];
    int pbFbus[13];
    int pbFbusl2c[13];
    int pbIrmc[13];
    char pad598[0x688 - 0x598];
    int *services;
    char pad68c[0x6e8 - 0x68c];
    int simu;
};

struct DD_callCtx {
    struct DD *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int DeviceData_IsValidAddress(const char *addr) __asm__("FUN_0807b89c");
int sDeviceData_DataAccessGetPhonebooks(struct DD *m, int service) __asm__("FUN_0807bbc4");
int sDeviceData_PhoneGetPhonebooks(struct DD *m) __asm__("FUN_0807bcd0");
int sDeviceData_GetDeviceID(struct DD *m, unsigned int storage, int create, int *id) __asm__("FUN_0807c3dc");
int DeviceData_GetSupportedStorages_SysCallResp(struct DD *m, void *pCallGCFStruct, int result,
                                                int *pStorageTypes, int *const pDeviceIds) __asm__("FUN_0808aac4");

extern const char msg_notOpen[] __asm__("s_0828a008");
extern const char msg_respFailed[] __asm__("s_0828a050");
extern const char msg_aborted[] __asm__("s_0828a0c0");
extern const char msg_discarded[] __asm__("s_0828a124");

void DD_GcfMsgMgr_Call_GetSupportedStoragesCB(void *arg, int status) __asm__("FUN_0807ccac");

static int sDeviceData_GetSupportedStorages(struct DD *m, int *types)
{
    int ret = 1;
    unsigned int st = 0;
    unsigned int i;
    unsigned int k;
    int valid;
    int read;

    if (m == 0)
        ret = 5;
    else {
        if (m->simu != 0) {
            types[5] = 1;
            types[7] = 1;
            types[6] = 1;
            types[8] = 1;
        }
        for (i = 0; i < m->serviceCount && ret == 1; i++) {
            if (DeviceData_GetControlMode(m) != 2) {
                ret = 3;
                CDispatcher_SendError2Router(m->owner, msg_notOpen);
                continue;
            }
            switch (m->services[i]) {
            case 1:
            case 2:
                if (m->pbPhone[12] == 0)
                    sDeviceData_PhoneGetPhonebooks(m);
                continue;
            case 3:
                read = m->pbIrmc[12];
                break;
            case 4:
                read = m->pbFbus[12];
                break;
            case 5:
                read = m->pbFbusl2c[12];
                break;
            case 6:
            case 7:
                read = m->pbPbap[12];
                break;
            case 8:
                read = m->pbSyncml[12];
                break;
            case 9:
                read = m->pbPbftp[12];
                break;
            default:
                continue;
            }
            if (read == 0 && DeviceData_IsValidAddress(m->addr) != 0)
                sDeviceData_DataAccessGetPhonebooks(m, m->services[i]);
        }
        for (k = 0; k < 12; k++) {
            valid = 1;
            switch (k) {
            case 0:
                st = 0;
                break;
            case 1:
                st = 1;
                break;
            case 2:
                st = 2;
                break;
            case 5:
                st = 4;
                break;
            case 4:
                st = 3;
                break;
            case 7:
                st = 9;
                break;
            case 8:
                st = 10;
                break;
            case 9:
                st = 11;
                break;
            case 10:
                st = 12;
                break;
            case 11:
                st = 13;
                break;
            case 3:
                st = 14;
                break;
            default:
                valid = 0;
                break;
            }
            if (valid != 0) {
                if (m->pbPhone[k] != 0 || m->pbIrmc[k] != 0 || m->pbFbus[k] != 0 || m->pbFbusl2c[k] != 0 ||
                    m->pbSyncml[k] != 0 || m->pbPbap[k] != 0 || m->pbPbftp[k] != 0)
                    types[st] = 1;
            }
        }
    }
    return ret;
}

void DD_GcfMsgMgr_Call_GetSupportedStoragesCB(void *arg, int status)
{
    struct DD_callCtx *ctx = arg;
    int types[15];
    int ids[15];
    int result;
    unsigned int i = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            StarRec_PAL_memset(types, 0, sizeof(types));
            StarRec_PAL_memset(ids, 0, sizeof(ids));
            result = sDeviceData_GetSupportedStorages(ctx->m, types);
            if (result == 1) {
                for (i = 0; i < 15; i++)
                    if (types[i] == 1)
                        sDeviceData_GetDeviceID(ctx->m, i, 1, &ids[i]);
            }
            if (DeviceData_GetSupportedStorages_SysCallResp(ctx->m, ctx->req, result, types, ids) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DeviceData_GetSupportedStorages_SysCallResp(ctx->m, ctx->req, 6, 0, 0) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
