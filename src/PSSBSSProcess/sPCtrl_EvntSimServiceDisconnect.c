/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_simDiscEvnt {
    struct PhoneCtrl *c;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_SimServiceRemoteDiscCB(void) __asm__("FUN_08143338");

extern const char msg_noEvnt[] __asm__("s_08344f44");
extern const char msg_mallocFailed[] __asm__("s_08344f8c");
extern const char msg_insertFailed[] __asm__("s_08344fcc");

int sPCtrl_EvntSimServiceDisconnect(struct PhoneCtrl *c, void *ev) __asm__("FUN_0814abc0");

int sPCtrl_EvntSimServiceDisconnect(struct PhoneCtrl *c, void *ev)
{
    int ret = 0;
    struct PhoneCtrl_simDiscEvnt *sd;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if ((sd = internStarRec_PAL_malloc(sizeof(*sd))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(sd, 0, sizeof(*sd));
        sd->c = c;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, sd, PCtrl_GcfMsgMgr_Event_SimServiceRemoteDiscCB) != 0) {
            internStarRec_PAL_free(sd);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
