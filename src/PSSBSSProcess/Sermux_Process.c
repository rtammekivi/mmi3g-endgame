/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MuxChan;

struct Sermux {
    void *owner;
    struct MuxChan *chan[5];
    unsigned int next;
    char pad1c[0xf4 - 0x1c];
    char ctl[0x174 - 0xf4];
    unsigned char rx[0xbc];
    void (*cb)(void *owner, unsigned char *p, unsigned int len);
};

int MuxCtl_GetTxFrame(void *ctl, void *dst, unsigned int *plen) __asm__("FUN_0815e400");
void Sermux_GetFlowState(void *p, unsigned int len, int cmd, unsigned char *out) __asm__("FUN_0815e66a");

void Sermux_Process(struct Sermux *m) __asm__("FUN_0815e768");

void Sermux_Process(struct Sermux *m)
{
    unsigned char flow[192];
    unsigned int len;

    len = 0xbb;
    while (MuxCtl_GetTxFrame(m->ctl, m->rx, &len) == 0) {
        Sermux_GetFlowState(m->rx, len, 1, flow);
        m->cb(m->owner, m->rx, len);
        len = 0xbb;
    }
}
