/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxChan {
    char pad0[0x60];
    int dlci;
    int state;
    char pad68[0x71 - 0x68];
    unsigned char v24;
};

struct SermuxLink {
    void *mux;
};

struct Sermux {
    void *owner;
    struct SermuxChan *chan[5];
    char pad18[0xf4 - 0x18];
    struct SermuxLink link;
};

void SermuxLink_Reset(struct SermuxLink *l) __asm__("FUN_0815da6c");
int Sermux_SendSABM(struct Sermux *m, int dlci, int addr) __asm__("FUN_0815daa4");
int Sermux_SendMSC(struct SermuxLink *l, int dlci, unsigned char v24, unsigned char brk) __asm__("FUN_0815dc14");

int Sermux_OpenPort(struct Sermux *m, int dlci, int addr) __asm__("FUN_0815e58c");

int Sermux_OpenPort(struct Sermux *m, int dlci, int addr)
{
    struct SermuxChan *c = 0;
    int ret;

    if (dlci != 0)
        c = m->chan[dlci];
    else
        SermuxLink_Reset(&m->link);
    ret = Sermux_SendSABM(m, dlci, addr);
    if (ret == 0) {
        if (c != 0) {
            m->chan[dlci]->dlci = addr;
            c->v24 = 13;
            ret = Sermux_SendMSC(&m->link, addr, 13, 0);
        }
    }
    return ret;
}
