/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Gcf;

struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BdmMsg {
    int type;
    void (*cb)(void);
    void *ctx;
    int pad[6];
};

struct BssGap {
    void *owner;
    void *cfg;
    void **dispatcher;
    char *devListFile;
    int bdmRefs;
    void *bdm;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_empty[] __asm__("s_0835b3c0");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_el_msg[] __asm__("s_083600ec");
extern const char s_el_ud[] __asm__("s_0836011c");
extern const char s_el_bdm[] __asm__("s_08360148");
extern const char s_el_write[] __asm__("s_08360174");
extern const char s_bl_create[] __asm__("s_083601a0");
extern const char s_bl_append[] __asm__("s_083601dc");
extern const char s_bl_common[] __asm__("s_08360234");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int GCFStruct_CreateRespHeader(void *req, struct Gcf **resp) __asm__("FUN_080489a0");
int GCFStruct_AppendStringFV(struct Gcf *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int BssGap_RespCommon(struct Gcf **gcf, const char *error) __asm__("FUN_081aa30c");
int BssGap_RespLocalAddressGet(const char *error, const char *address) __asm__("FUN_081ab214");

void BssGap_ExecLocalAddressGet(struct BssMsg *m) __asm__("FUN_081abdb0");
void BssGap_BusyLocalAddressGet(void *req) __asm__("FUN_081abe44");

void BssGap_ExecLocalAddressGet(struct BssMsg *m)
{
    struct BssGap *g;
    void *bdm;
    struct BdmMsg b;
    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_el_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_el_ud);
    else if ((bdm = g->bdm) == 0) {
        CDispatcher_SendError2Router(g->owner, s_el_bdm);
        BssGap_RespLocalAddressGet(s_GAP_ERROR_DEFAULT, 0);
    } else {
        b.type = 7;
        b.cb = BssGap_BdmCallback;
        b.ctx = g;
        if (io_write(bdm, &b, 0) != 0) {
            CDispatcher_SendError2Router(g->owner, s_el_write);
            BssGap_RespLocalAddressGet(s_GAP_ERROR_DEFAULT, 0);
        }
    }
}

void BssGap_BusyLocalAddressGet(void *req)
{
    struct Gcf *resp = 0;
    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bl_create);
    else if (GCFStruct_AppendStringFV(resp, s_address, s_empty) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bl_append);
    else if (!BssGap_RespCommon(&resp, s_GAP_ERROR_BUSY))
        CDispatcher_SendError2Router(bssgap.owner, s_bl_common);
}
