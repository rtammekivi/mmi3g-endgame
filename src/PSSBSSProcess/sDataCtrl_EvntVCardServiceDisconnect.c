/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
    char pad04[0x4c - 0x04];
    void *gcfMsgMgr;
};

struct DataCtrl_vcSvcDiscEvnt {
    struct DataCtrl *c;
    char address[20];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void DCtrl_GcfMsgMgr_Event_VCardServiceDisconnectCB(void *pEvt, int cmd) __asm__("FUN_080b5b68");

extern const char msg_noEvnt[] __asm__("s_08262a28");
extern const char key_address[] __asm__("s_082621cc");
extern const char msg_getAddress[] __asm__("s_08262a74");
extern const char msg_mallocFailed[] __asm__("s_08262ac4");
extern const char msg_insertFailed[] __asm__("s_08262b0c");

int sDataCtrl_EvntVCardServiceDisconnect(struct DataCtrl *c, void *ev) __asm__("FUN_08061988");

int sDataCtrl_EvntVCardServiceDisconnect(struct DataCtrl *c, void *ev)
{
    int ret = 0;
    const char *address = 0;
    struct DataCtrl_vcSvcDiscEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetString(ev, key_address, &address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_getAddress);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        StarRec_PAL_strncpy(e->address, address, 17);
        e->c = c;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, DCtrl_GcfMsgMgr_Event_VCardServiceDisconnectCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
