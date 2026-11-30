/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
    char pad10[40 - 0x10];
    unsigned int flags;
};

struct VCard_pushStart {
    struct VCard *vc;
    int handle;
    char name[64];
    char type[32];
    int length;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void VCardDyn_GcfMsgMgr_Event_BssOppServerPushStartCB(void) __asm__("FUN_0809d588");

extern const char msg_noEvnt[] __asm__("s_082bd95c");
extern const char msg_type[] __asm__("s_082bd9ac");
extern const char key_name[] __asm__("s_082bd9ec");
extern const char msg_name[] __asm__("s_082bd9f4");
extern const char key_type[] __asm__("s_082bda50");
extern const char msg_typeStr[] __asm__("s_082bda58");
extern const char key_length[] __asm__("s_082bdab4");
extern const char msg_length[] __asm__("s_082bdabc");
extern const char key_handle[] __asm__("s_082bdb1c");
extern const char msg_handle[] __asm__("s_082bdb24");
extern const char msg_ignored[] __asm__("s_082bdb84");
extern const char msg_malloc[] __asm__("s_082bdbfc");
extern const char msg_insert[] __asm__("s_082bdc54");

int sVCardDyn_BssOppServerPushStart_EvntCB(struct VCard *vc, int *ev) __asm__("FUN_080a126c");

int sVCardDyn_BssOppServerPushStart_EvntCB(struct VCard *vc, int *ev)
{
    int ret = 0;
    const char *name = 0;
    const char *type = 0;
    int *length = 0;
    int *handle = 0;
    unsigned int mask = 0x800;
    struct VCard_pushStart *d;

    if (vc == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEvnt);
    } else if (ev[0] != 4) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_type);
    } else if (GCFStruct_GetString(ev, key_name, &name) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_name);
    else if (GCFStruct_GetString(ev, key_type, &type) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_typeStr);
    else if (GCFStruct_GetInteger(ev, key_length, &length) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_length);
    else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_handle);
    else if (vc->flags & mask)
        CDispatcher_SendInfo2Router(vc->owner, msg_ignored);
    else {
        d = internStarRec_PAL_malloc(sizeof(*d));
        if (d == 0)
            CDispatcher_SendError2Router(vc->owner, msg_malloc);
        else {
            StarRec_PAL_memset(d, 0, sizeof(*d));
            d->vc = vc;
            d->handle = *handle;
            d->length = *length;
            StarRec_PAL_strncpy(d->name, name, sizeof(d->name) - 1);
            StarRec_PAL_strncpy(d->type, type, sizeof(d->type) - 1);
            if (GCFMsgMgr_InsertEvent(vc->gcfMsgMgr, d, VCardDyn_GcfMsgMgr_Event_BssOppServerPushStartCB) != 0) {
                internStarRec_PAL_free(d);
                CDispatcher_SendError2Router(vc->owner, msg_insert);
            } else
                vc->flags |= 8;
        }
    }
    return ret;
}
