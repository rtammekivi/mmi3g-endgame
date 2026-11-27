/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad4[0xd0 - 4];
    unsigned int flags;
    char padd4[0x380 - 0xd4];
    int msgQueue;
};

struct Phonebook_msg {
    int type;
    int handle;
    char pad8[0x254 - 8];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int MsgQueue_TrySendMsg(int q, void *msg, int prio) __asm__("FUN_08048c78");

extern const char msg_noEvnt[] __asm__("s_0825eae0");
extern const char msg_notDownloading[] __asm__("s_0825eb30");
extern const char id_handle[] __asm__("s_0825eb88");
extern const char msg_getIntegerFailed[] __asm__("s_0825eb90");
extern const char msg_mallocFailed[] __asm__("s_0825ebf8");
extern const char msg_sendFailed[] __asm__("s_0825ec4c");

int sPhonebook_BssFbusDisconnected_EvntCB(struct Phonebook *c, void *ev) __asm__("FUN_0805f0f0");

int sPhonebook_BssFbusDisconnected_EvntCB(struct Phonebook *c, void *ev)
{
    int ret = 1;
    int *handle = 0;
    struct Phonebook_msg *m;

    if (c == 0)
        ;
    else if (ev == 0)
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    else if (c->flags & 1 ? 0 : 1)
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
        } else
            ret = 0;
    }
    return ret;
}
