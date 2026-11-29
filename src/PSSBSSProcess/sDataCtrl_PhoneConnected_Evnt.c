/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
    char pad04[0x4c - 0x04];
    void *gcfMsgMgr;
};

struct DataCtrl_phoneConnEvnt {
    struct DataCtrl *c;
    char name[64];
    char service[64];
    char address[20];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void DCtrl_GcfMsgMgr_Event_PhoneConnectedCB(void *pEvt, int cmd) __asm__("FUN_080b5490");

extern const char msg_noEvnt[] __asm__("s_0826212c");
extern const char key_phoneName[] __asm__("s_08262174");
extern const char msg_nameTooLong[] __asm__("s_08262180");
extern const char key_address[] __asm__("s_082621cc");
extern const char msg_getName[] __asm__("s_082621d4");
extern const char key_service[] __asm__("s_08262220");
extern const char msg_getService[] __asm__("s_08262228");
extern const char msg_addrTooLong[] __asm__("s_08262270");
extern const char msg_mallocFailed[] __asm__("s_082622b0");
extern const char msg_insertFailed[] __asm__("s_082622f0");

int sDataCtrl_PhoneConnected_Evnt(struct DataCtrl *c, void *ev) __asm__("FUN_08061380");

int sDataCtrl_PhoneConnected_Evnt(struct DataCtrl *c, void *ev)
{
    int ret = 0;
    const char *name = 0;
    const char *address = 0;
    const char *service = 0;
    struct DataCtrl_phoneConnEvnt *e;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetString(ev, key_phoneName, &name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_getName);
    } else if (StarRec_PAL_strlen(name) > 63) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_nameTooLong);
    } else if (GCFStruct_GetString(ev, key_address, &address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_getName);
    } else if (GCFStruct_GetString(ev, key_service, &service) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_getService);
    } else if (StarRec_PAL_strlen(address) > 17) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_addrTooLong);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        e->c = c;
        StarRec_PAL_memset(e->name, 0, sizeof(e->name));
        StarRec_PAL_strcpy(e->name, name);
        StarRec_PAL_strcpy(e->address, address);
        StarRec_PAL_strcpy(e->service, service);
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, e, DCtrl_GcfMsgMgr_Event_PhoneConnectedCB) != 0) {
            internStarRec_PAL_free(e);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
