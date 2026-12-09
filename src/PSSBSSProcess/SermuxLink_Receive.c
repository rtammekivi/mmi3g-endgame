/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Sermux;

struct SermuxLink {
    struct Sermux *mux;
};

void SermuxLink_RecvCtrl(struct SermuxLink *l, unsigned int type, unsigned int dlci, unsigned int x)
    __asm__("FUN_0815df0c");
int SermuxLink_ParseCtrl(struct SermuxLink *l, unsigned char *buf, int len, int *kick) __asm__("FUN_0815e064");
void Sermux_Process(struct Sermux *m) __asm__("FUN_0815e768");
void Sermux_Kick(struct Sermux *m) __asm__("FUN_0815e6a0");

void SermuxLink_Receive(struct SermuxLink *l, unsigned char *buf, unsigned int len) __asm__("FUN_0815e268");

static __inline__ void SermuxLink_RecvUIH(struct SermuxLink *l, unsigned char *f, int *kick)
{
    unsigned int n;
    unsigned char *p;

    n = f[2] >> 1;
    p = f + 3;
    if ((f[2] & 1) ^ 1)
        n += (*p++ >> 1) << 7;
    if (n != 0)
        SermuxLink_ParseCtrl(l, p, n, kick);
}

void SermuxLink_Receive(struct SermuxLink *l, unsigned char *buf, unsigned int len)
{
    int kick = 0;
    unsigned int addr;
    char c;
    int cr;
    int pf;

    if (len != 0) {
        addr = buf[0];
        cr = 1;
        if (!(addr & 2))
            cr = 0;
        c = buf[1];
        pf = 0;
        if (c & 0x10)
            pf = 1;
        buf[1] = c & 0xef;
        switch (buf[1]) {
        case 0x63:
            if (cr && pf)
                SermuxLink_RecvCtrl(l, 0x63, addr >> 2, 0);
            break;
        case 0x0f:
            SermuxLink_RecvCtrl(l, 0x0f, addr >> 2, 0);
            break;
        case 0xef:
            SermuxLink_RecvUIH(l, buf, &kick);
            break;
        }
    }
    Sermux_Process(l->mux);
    if (kick == 1)
        Sermux_Kick(l->mux);
}
