/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ModemChat {
    char *script;
    char *pos;
    void *thread;
    char padc[0x18 - 0xc];
    int running;
};

struct Modem {
    void *owner;
    char pad4[0xe4 - 4];
    struct ModemChat chat;
};

int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadCreate(void *thread, void *(*func)(struct Modem *), void *arg) __asm__("FUN_08048984");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *sModem_ChatThread(struct Modem *m) __asm__("FUN_08165d00");

extern const char msg_chatInit[] __asm__("s_08353844");

int sModem_ChatStart(struct Modem *m, char *script) __asm__("FUN_08165de4");

int sModem_ChatStart(struct Modem *m, char *script)
{
    struct ModemChat *c = &m->chat;
    void *status;
    struct ModemChat *d;
    char *p;

    if (c->script != 0)
        goto fail;
    status = 0;
    p = script;
    d = c;
    if (c->running != 0 && StarRec_PAL_ThreadWait(c->thread, &status) != 0) {
        internStarRec_PAL_free(p);
        p = 0;
    }
    d->pos = p;
    d->script = p;
    if (p == 0)
        goto fail;
    if (StarRec_PAL_ThreadCreate(c->thread, sModem_ChatThread, m) != 0) {
fail:
        CDispatcher_SendError2Router(m->owner, msg_chatInit);
        return 1;
    }
    c->running = 1;
    return 0;
}
