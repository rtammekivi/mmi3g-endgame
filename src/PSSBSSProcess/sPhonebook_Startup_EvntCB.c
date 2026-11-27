/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad4[0x0c - 4];
    void *gcfMsgMgr;
};

struct Phonebook_simDiscEvnt {
    struct Phonebook *c;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sPhonebook_StartupEvent(void) __asm__("FUN_08052fc0");

extern const char msg_noEvnt[] __asm__("s_0825ce8c");
extern const char msg_mallocFailed[] __asm__("s_0825ced0");
extern const char msg_insertFailed[] __asm__("s_0825cf0c");

int sPhonebook_Startup_EvntCB(struct Phonebook *c, void *ev) __asm__("FUN_0805e520");

int sPhonebook_Startup_EvntCB(struct Phonebook *c, void *ev)
{
    int ret = 0;
    struct Phonebook_simDiscEvnt *sd;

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
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, sd, sPhonebook_StartupEvent) != 0) {
            StarRec_PAL_MemFree(sd);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
