/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x514 - 0x04];
    char slAddress[18];
};

struct BtDev {
    char pad[0x130];
    int services;
    int versions;
    int f138;
    int f13c;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_el_msg[] __asm__("s_08365980");
extern const char s_el_ud[] __asm__("s_083659b0");
extern const char s_el_find[] __asm__("s_083659d8");
extern const char s_el_get[] __asm__("s_08365a08");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned bt_devIndex(const char *addr) __asm__("FUN_081e0994");
unsigned bt_devGetCount(void) __asm__("FUN_081e08b0");
struct BtDev *bt_devGet(unsigned i) __asm__("FUN_081e08c8");
int BssGap_RespServiceListGet(const char *error, int a, int b, int c, int d) __asm__("FUN_081af7dc");

void BssGap_ExecServiceListGet(struct BssMsg *m) __asm__("FUN_081afc70");

void BssGap_ExecServiceListGet(struct BssMsg *m)
{
    struct BssGap *g;
    unsigned idx;
    struct BtDev *d;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_el_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_el_ud);
        return;
    }
    idx = bt_devIndex(bssgap.slAddress);
    if (idx >= bt_devGetCount()) {
        CDispatcher_SendError2Router(g->owner, s_el_find);
        BssGap_RespServiceListGet(s_GAP_ERROR_DEFAULT, 0, 0, 0, 0);
    } else if ((d = bt_devGet(idx)) == 0) {
        CDispatcher_SendError2Router(g->owner, s_el_get);
        BssGap_RespServiceListGet(s_GAP_ERROR_DEFAULT, 0, 0, 0, 0);
    } else
        BssGap_RespServiceListGet(s_GAP_ERROR_NONE, d->services, d->versions, d->f138, d->f13c);
}
