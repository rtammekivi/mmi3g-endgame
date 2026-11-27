/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad4[0x8c - 4];
    unsigned int flags;
    char pad90[0xec - 0x90];
    int msgQueue;
};

struct DeviceData_msg {
    int type;
    int handle;
    char pad8[0xd4 - 8];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int MsgQueue_TrySendMsg(int q, void *msg, int prio) __asm__("FUN_08048c78");

extern const char msg_noEvnt[] __asm__("s_082a1c18");
extern const char msg_notDownloading[] __asm__("s_082a1c68");
extern const char id_handle[] __asm__("s_0829f02c");
extern const char msg_getIntegerFailed[] __asm__("s_082a1cc0");
extern const char msg_mallocFailed[] __asm__("s_082a1d20");
extern const char msg_sendFailed[] __asm__("s_082a1d78");

int sDeviceData_BssPBFTPDisconnected_EvntCB(struct DeviceData *c, void *ev) __asm__("FUN_0808da88");

int sDeviceData_BssPBFTPDisconnected_EvntCB(struct DeviceData *c, void *ev)
{
    int ret = 0;
    int *handle = 0;
    struct DeviceData_msg *m;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (c->flags & 1 ? 0 : 1)
        CDispatcher_SendError2Router(c->owner, msg_notDownloading);
    else if (GCFStruct_GetInteger(ev, id_handle, &handle) != 0)
        CDispatcher_SendError2Router(c->owner, msg_getIntegerFailed);
    else if ((m = internStarRec_PAL_malloc(sizeof(*m))) == 0)
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    else {
        StarRec_PAL_memset(m, 0, sizeof(*m));
        m->type = 2;
        m->handle = *handle;
        if (MsgQueue_TrySendMsg(c->msgQueue, m, 0) != 0) {
            internStarRec_PAL_free(m);
            CDispatcher_SendError2Router(c->owner, msg_sendFailed);
        }
    }
    return ret;
}
