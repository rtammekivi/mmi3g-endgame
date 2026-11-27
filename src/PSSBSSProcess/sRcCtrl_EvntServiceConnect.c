/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *msgMgr;
};

struct RcConnectEvnt {
    struct RcCtrl *rc;
    char address[18];
    char service[64];
    char instance[64];
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sRcCtrl_ServiceConnectEvent(void) __asm__("FUN_0811c974");
int sRcCtrl_EvntServiceConnect(struct RcCtrl *rc, void *gcf) __asm__("FUN_08103460");

extern const char key_instance[] __asm__("s_082f1988");
extern const char key_address[] __asm__("s_082f2004");
extern const char key_service[] __asm__("s_082f2060");
extern const char key_handle[] __asm__("s_082f20bc");
extern const char msg_escInvalid[] __asm__("s_082f1f6c");
extern const char msg_escInstance[] __asm__("s_082f1fb0");
extern const char msg_escAddress[] __asm__("s_082f200c");
extern const char msg_escService[] __asm__("s_082f2068");
extern const char msg_escHandle[] __asm__("s_082f20c4");
extern const char msg_escMalloc[] __asm__("s_082f2118");
extern const char msg_escInsert[] __asm__("s_082f2154");

int sRcCtrl_EvntServiceConnect(struct RcCtrl *rc, void *gcf)
{
    int failed = 0;
    const char *instance = 0;
    const char *address = 0;
    const char *service = 0;
    int *handle = 0;
    struct RcConnectEvnt *ev;

    if (rc == 0) {
        failed = 1;
    } else if (gcf == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_escInvalid);
    } else if (GCFStruct_GetString(gcf, key_instance, &instance) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_escInstance);
    } else if (GCFStruct_GetString(gcf, key_address, &address) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_escAddress);
    } else if (GCFStruct_GetString(gcf, key_service, &service) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_escService);
    } else if (GCFStruct_GetInteger(gcf, key_handle, &handle) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_escHandle);
    } else if ((ev = internStarRec_PAL_malloc(sizeof(*ev))) == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_escMalloc);
    } else {
        ev->rc = rc;
        ev->handle = *handle;
        StarRec_PAL_memset(ev->address, 0, sizeof(ev->address));
        StarRec_PAL_strncpy(ev->address, address, sizeof(ev->address) - 1);
        StarRec_PAL_memset(ev->instance, 0, sizeof(ev->instance));
        StarRec_PAL_strncpy(ev->instance, instance, sizeof(ev->instance) - 1);
        StarRec_PAL_memset(ev->service, 0, sizeof(ev->service));
        StarRec_PAL_strncpy(ev->service, service, sizeof(ev->service) - 1);
        if (GCFMsgMgr_InsertEvent(rc->msgMgr, ev, sRcCtrl_ServiceConnectEvent) != 0) {
            internStarRec_PAL_free(ev);
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_escInsert);
        }
    }
    return failed;
}
