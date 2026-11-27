/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GapConn {
    int used;
    void *a;
    void *b;
    void *c;
    void *d;
};

struct GapEntry {
    void *data;
    int pad[12];
};

struct BssGap {
    void *owner;
    int pad[8];
    struct GapEntry *entries;
    int numEntries;
    int numConns;
    int active;
    struct GapConn *conns;
    int pad2;
    void *codec;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_remove_inval[] __asm__("s_0835cf38");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssGap_RemoveServiceConnection(int id) __asm__("FUN_081a9418");

void BssGap_RemoveServiceConnection(int id)
{
    struct GapConn *c;
    if (id <= 0 || bssgap.numConns < id) {
        CDispatcher_SendError2Router(bssgap.owner, s_remove_inval);
        return;
    }
    id--;
    if (bssgap.conns[id].a) {
        internStarRec_PAL_free(bssgap.conns[id].a);
        bssgap.conns[id].a = 0;
    }
    if (bssgap.conns[id].b) {
        internStarRec_PAL_free(bssgap.conns[id].b);
        bssgap.conns[id].b = 0;
    }
    if (bssgap.conns[id].c) {
        internStarRec_PAL_free(bssgap.conns[id].c);
        bssgap.conns[id].c = 0;
    }
    if (bssgap.conns[id].d) {
        internStarRec_PAL_free(bssgap.conns[id].d);
        bssgap.conns[id].d = 0;
    }
    if (bssgap.conns[id].used == 1) {
        bssgap.conns[id].used = 0;
        if (bssgap.active > 0)
            bssgap.active--;
    }
}
