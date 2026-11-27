/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad4[0x0c - 4];
    void *gcfMsgMgr;
};

struct DeviceData_simDiscEvnt {
    struct DeviceData *c;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sDeviceData_StartupEvent(void) __asm__("FUN_0807b844");

extern const char msg_noEvnt[] __asm__("s_0829defc");
extern const char msg_mallocFailed[] __asm__("s_0829df40");
extern const char msg_insertFailed[] __asm__("s_0829df7c");

int sDeviceData_Startup_EvntCB(struct DeviceData *c, void *ev) __asm__("FUN_0808b710");

int sDeviceData_Startup_EvntCB(struct DeviceData *c, void *ev)
{
    int ret = 0;
    struct DeviceData_simDiscEvnt *sd;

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
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, sd, sDeviceData_StartupEvent) != 0) {
            StarRec_PAL_MemFree(sd);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
