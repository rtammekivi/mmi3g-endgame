/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess_Port {
    int open;
    int owned;
    char pad8[20 - 8];
    void *sermux;
    char pad18[56 - 24];
    int pending;
};

struct NetAccess {
    char pad0[0x3dc];
    char sermuxMgr[0x41c - 0x3dc];
    struct NetAccess_Port ports[4];
};

void SermuxMgr_Reset(void *mgr) __asm__("FUN_0815e494");
void Sermux_Close(void **sermux) __asm__("FUN_0815d29c");

void sNetAccess_ResetSermuxPorts(struct NetAccess *n) __asm__("FUN_0814f120");

void sNetAccess_ResetSermuxPorts(struct NetAccess *n)
{
    int i;
    struct NetAccess_Port *p;

    SermuxMgr_Reset(n->sermuxMgr);
    for (i = 1; i <= 4; i++) {
        p = &n->ports[i - 1];
        p->pending = 0;
        if (p->sermux != 0)
            Sermux_Close(&p->sermux);
        p->sermux = 0;
    }
}
