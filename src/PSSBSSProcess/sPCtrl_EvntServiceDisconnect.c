/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_svcDisconnect {
    struct PhoneCtrl *m;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void) __asm__("FUN_08142db8");

extern const char msg_noEvnt[] __asm__("s_08343c7c");
extern const char str_handle[] __asm__("s_08343b9c");
extern const char msg_handle[] __asm__("s_08343cc0");
extern const char msg_mallocFailed[] __asm__("s_08343d18");
extern const char msg_insertFailed[] __asm__("s_08343d58");

int sPCtrl_EvntServiceDisconnect(struct PhoneCtrl *m, void *ev) __asm__("FUN_08149ee0");

int sPCtrl_EvntServiceDisconnect(struct PhoneCtrl *m, void *ev)
{
    int ret = 0;
    int *handle = 0;
    struct PhoneCtrl_svcDisconnect *sd;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_handle);
    } else {
        sd = internStarRec_PAL_malloc(sizeof(*sd));
        if (sd == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sd->m = m;
            sd->handle = *handle;
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, sd, PCtrl_GcfMsgMgr_Event_ServiceDisconnectCB) != 0) {
                internStarRec_PAL_free(sd);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
