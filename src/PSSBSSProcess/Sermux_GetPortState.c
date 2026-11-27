/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct SermuxChan {
    char pad0[0x64];
    int state;
};

struct SermuxLink {
    char pad0[0x2c];
    int state;
};

struct Sermux {
    void *owner;
    struct SermuxChan *chan[5];
    char pad18[0xf4 - 0x18];
    struct SermuxLink link;
};

int Sermux_GetPortState(struct Sermux *m, int dlci) __asm__("FUN_0815e630");

int Sermux_GetPortState(struct Sermux *m, int dlci)
{
    int state = 7;
    struct SermuxChan *c;

    if (dlci == 0)
        state = m->link.state;
    else {
        c = m->chan[dlci];
        if (c != 0)
            state = c->state;
    }
    return state;
}
