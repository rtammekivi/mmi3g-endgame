/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
struct SermuxChan {
    char pad0[0x60];
    int dlci;
};

struct Sermux {
    void *owner;
    struct SermuxChan *chan[5];
};

int Sermux_SendDISC(struct Sermux *m, int dlci, int addr) __asm__("FUN_0815db50");

int Sermux_ClosePort(struct Sermux *m, int dlci) __asm__("FUN_0815e60c");

int Sermux_ClosePort(struct Sermux *m, int dlci)
{
    return Sermux_SendDISC(m, dlci, m->chan[dlci]->dlci);
}
