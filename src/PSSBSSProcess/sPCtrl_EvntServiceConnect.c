/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_svcConnect {
    struct PhoneCtrl *m;
    char address[18];
    char service[64];
    char instance[64];
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_ServiceConnectCB(void) __asm__("FUN_08142710");

extern const char msg_noEvnt[] __asm__("s_08343a54");
extern const char str_instance[] __asm__("s_08343a98");
extern const char msg_instance[] __asm__("s_08343aa4");
extern const char str_address[] __asm__("s_08343af8");
extern const char msg_address[] __asm__("s_08343b00");
extern const char str_service[] __asm__("s_08343b50");
extern const char msg_service[] __asm__("s_08343b58");
extern const char str_handle[] __asm__("s_08343b9c");
extern const char msg_handle[] __asm__("s_08343ba4");
extern const char msg_mallocFailed[] __asm__("s_08343bf4");
extern const char msg_insertFailed[] __asm__("s_08343c3c");

int sPCtrl_EvntServiceConnect(struct PhoneCtrl *m, void *ev) __asm__("FUN_08149d70");

int sPCtrl_EvntServiceConnect(struct PhoneCtrl *m, void *ev)
{
    int ret = 0;
    const char *instance = 0;
    const char *address = 0;
    const char *service = 0;
    int *handle = 0;
    struct PhoneCtrl_svcConnect *sc;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetString(ev, str_instance, &instance) != 0)
        CDispatcher_SendError2Router(m->owner, msg_instance);
    else if (GCFStruct_GetString(ev, str_address, &address) != 0)
        CDispatcher_SendError2Router(m->owner, msg_address);
    else if (GCFStruct_GetString(ev, str_service, &service) != 0)
        CDispatcher_SendError2Router(m->owner, msg_service);
    else if (GCFStruct_GetInteger(ev, str_handle, &handle) != 0)
        CDispatcher_SendError2Router(m->owner, msg_handle);
    else {
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0)
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        else {
            sc->m = m;
            sc->handle = *handle;
            StarRec_PAL_memset(sc->address, 0, sizeof(sc->address));
            StarRec_PAL_strncpy(sc->address, address, sizeof(sc->address) - 1);
            StarRec_PAL_memset(sc->instance, 0, sizeof(sc->instance));
            StarRec_PAL_strncpy(sc->instance, instance, sizeof(sc->instance) - 1);
            StarRec_PAL_memset(sc->service, 0, sizeof(sc->service));
            StarRec_PAL_strncpy(sc->service, service, sizeof(sc->service) - 1);
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, sc, PCtrl_GcfMsgMgr_Event_ServiceConnectCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
