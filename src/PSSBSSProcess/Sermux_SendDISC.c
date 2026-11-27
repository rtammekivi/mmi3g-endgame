/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxChan {
    char pad0[0x64];
    int state;
};

struct SermuxRing {
    int base;
    unsigned int size;
    unsigned int used;
};

struct SermuxLink {
    void *mux;
    struct SermuxRing ring;
    char pad10[0x2c - 0x10];
    int state;
};

struct Sermux {
    void *owner;
    struct SermuxChan *chan[5];
    char pad18[0xf4 - 0x18];
    struct SermuxLink link;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
unsigned char Sermux_CalcFCS(const unsigned char *p, int len) __asm__("FUN_0815d17c");
int SermuxRing_Write(struct SermuxRing *r, const void *p, int len) __asm__("FUN_081640ec");
void Sermux_Process(struct Sermux *m) __asm__("FUN_0815e768");

extern const unsigned char sermux_disc[6] __asm__("d_08350d90+262");

int Sermux_SendDISC(struct Sermux *m, int dlci, int addr) __asm__("FUN_0815db50");

int Sermux_SendDISC(struct Sermux *m, int dlci, int addr)
{
    unsigned char frame[6];
    int ret = 0;
    int *state;
    struct SermuxRing *ring;

    memcpy(frame, sermux_disc, 6);
    state = &m->link.state;
    if (dlci != 0) {
        if (m->chan[dlci] == 0)
            return 1;
        state = &m->chan[dlci]->state;
    }
    if (*state != 7 && *state != 0) {
        frame[1] = (unsigned char)addr << 2 | 3;
        frame[4] = Sermux_CalcFCS(frame + 1, 3);
        ring = &m->link.ring;
        if (ring->size - ring->used > 5) {
            SermuxRing_Write(ring, frame, 6);
            *state = 6;
            Sermux_Process(m);
        } else
            ret = 5;
    } else if (*state != 0)
        ret = 1;
    return ret;
}
