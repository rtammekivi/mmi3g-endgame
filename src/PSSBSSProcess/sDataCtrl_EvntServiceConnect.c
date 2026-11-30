/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
    char pad04[0x4c - 0x04];
    void *gcfMsgMgr;
};

struct DataCtrl_svcConnEvnt {
    struct DataCtrl *c;
    char address[18];
    char service[64];
    char instance[64];
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void DCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pEvt, int cmd) __asm__("FUN_080b589c");

extern const char msg_noEvnt[] __asm__("s_08262518");
extern const char key_instance[] __asm__("s_0826255c");
extern const char msg_instance[] __asm__("s_08262568");
extern const char key_address[] __asm__("s_082621cc");
extern const char msg_address[] __asm__("s_082625c0");
extern const char key_service[] __asm__("s_08262220");
extern const char msg_service[] __asm__("s_08262614");
extern const char key_handle[] __asm__("s_08262668");
extern const char msg_handle[] __asm__("s_08262670");
extern const char msg_mallocFailed[] __asm__("s_082626c4");
extern const char msg_insertFailed[] __asm__("s_08262704");

int sDataCtrl_EvntServiceConnect(struct DataCtrl *c, void *ev) __asm__("FUN_08061648");

int sDataCtrl_EvntServiceConnect(struct DataCtrl *c, void *ev)
{
    int ret = 0;
    const char *instance = 0;
    const char *address = 0;
    const char *service = 0;
    int *handle = 0;
    struct DataCtrl_svcConnEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetString(ev, key_instance, &instance) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_instance);
    } else if (GCFStruct_GetString(ev, key_address, &address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_address);
    } else if (GCFStruct_GetString(ev, key_service, &service) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_service);
    } else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_handle);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        e->c = c;
        e->handle = *handle;
        StarRec_PAL_memset(e->address, 0, sizeof(e->address));
        StarRec_PAL_strncpy(e->address, address, 17);
        StarRec_PAL_memset(e->instance, 0, sizeof(e->instance));
        StarRec_PAL_strncpy(e->instance, instance, 63);
        StarRec_PAL_memset(e->service, 0, sizeof(e->service));
        StarRec_PAL_strncpy(e->service, service, 63);
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, DCtrl_GcfMsgMgr_Event_ServiceConnectCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
