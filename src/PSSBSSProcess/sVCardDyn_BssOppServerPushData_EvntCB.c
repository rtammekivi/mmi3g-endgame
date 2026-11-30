/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
};

struct VCard_pushData {
    struct VCard *vc;
    int handle;
    char *data;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void VCardDyn_GcfMsgMgr_Event_BssOppServerPushDataCB(void) __asm__("FUN_0809d750");

extern const char msg_noEvnt[] __asm__("s_082bdcac");
extern const char msg_type[] __asm__("s_082bdcfc");
extern const char key_handle[] __asm__("s_082bdb1c");
extern const char msg_handle[] __asm__("s_082bdd3c");
extern const char key_data[] __asm__("s_082bdd9c");
extern const char msg_data[] __asm__("s_082bdda4");
extern const char msg_malloc[] __asm__("s_082bde00");
extern const char msg_mallocData[] __asm__("s_082bde60");
extern const char msg_insert[] __asm__("s_082bdecc");

int sVCardDyn_BssOppServerPushData_EvntCB(struct VCard *vc, int *ev) __asm__("FUN_080a13f0");

int sVCardDyn_BssOppServerPushData_EvntCB(struct VCard *vc, int *ev)
{
    int ret = 0;
    int failed = 0;
    const char *data = 0;
    int *handle = 0;
    struct VCard_pushData *d;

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
    else if (GCFStruct_GetString(ev, key_data, &data) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_data);
    else {
        d = internStarRec_PAL_malloc(sizeof(*d));
        if (d == 0)
            CDispatcher_SendError2Router(vc->owner, msg_malloc);
        else {
            StarRec_PAL_memset(d, 0, sizeof(*d));
            d->data = 0;
            d->data = internStarRec_PAL_malloc(StarRec_PAL_strlen(data) + 1);
            if (d->data == 0) {
                failed = 1;
                CDispatcher_SendError2Router(vc->owner, msg_mallocData);
            } else {
                d->handle = *handle;
                d->vc = vc;
                StarRec_PAL_strcpy(d->data, data);
                if (GCFMsgMgr_InsertEvent(vc->gcfMsgMgr, d, VCardDyn_GcfMsgMgr_Event_BssOppServerPushDataCB) != 0) {
                    failed = 1;
                    CDispatcher_SendError2Router(vc->owner, msg_insert);
                }
            }
            if (failed == 1) {
                if (d != 0) {
                    if (d->data != 0)
                        internStarRec_PAL_free(d->data);
                    internStarRec_PAL_free(d);
                }
                ret = 0;
            }
        }
    }
    return ret;
}
