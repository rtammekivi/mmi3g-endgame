/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
    char pad10[40 - 0x10];
    unsigned int flags;
};

struct VCard_pushEvnt {
    struct VCard *vc;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void VCardDyn_GcfMsgMgr_Event_BssOppServerPushAbortedCB(void) __asm__("FUN_0809bcd0");

extern const char msg_noEvnt[] __asm__("s_082be15c");
extern const char msg_type[] __asm__("s_082be1ac");
extern const char key_handle[] __asm__("s_082bdb1c");
extern const char msg_handle[] __asm__("s_082be1f0");
extern const char msg_ignored[] __asm__("s_082be250");
extern const char msg_malloc[] __asm__("s_082be2c8");
extern const char msg_insert[] __asm__("s_082be328");

int sVCardDyn_BssOppServerPushAborted_EvntCB(struct VCard *vc, int *ev) __asm__("FUN_080a161c");

int sVCardDyn_BssOppServerPushAborted_EvntCB(struct VCard *vc, int *ev)
{
    int ret = 0;
    int *handle = 0;
    struct VCard_pushEvnt *d;
    unsigned int mask = 0x800;

    if (vc == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEvnt);
    } else if (ev[0] != 4) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_type);
    } else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_handle);
    else {
        vc->flags |= 0x4000;
        if (vc->flags & mask)
            CDispatcher_SendInfo2Router(vc->owner, msg_ignored);
        else {
            d = internStarRec_PAL_malloc(sizeof(*d));
            if (d == 0)
                CDispatcher_SendError2Router(vc->owner, msg_malloc);
            else {
                d->vc = vc;
                d->handle = *handle;
                if (GCFMsgMgr_InsertEvent(vc->gcfMsgMgr, d, VCardDyn_GcfMsgMgr_Event_BssOppServerPushAbortedCB) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_insert);
            }
        }
    }
    return ret;
}
