/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxChan {
    char pad0[0x60];
    unsigned int dlci;
};

struct Sermux {
    void *owner;
    struct SermuxChan *chan[5];
    int f18;
    int version;
};

struct SermuxLink {
    struct Sermux *mux;
    char pad04[0x30 - 0x04];
    int state;
    unsigned int f34;
    unsigned char hdr[32];
    unsigned char *frame;
};

void MuxChan_SetF64(struct SermuxChan *c, int v) __asm__("FUN_0815d58e") __attribute__((nothrow));
int Sermux_SendVersion(struct SermuxLink *l, int process, unsigned char type, unsigned int ver) __asm__("FUN_0815dcd4");
void SermuxLink_SetState(struct SermuxLink *l, int state) __asm__("FUN_0815ded8");

void SermuxLink_RecvCtrl(struct SermuxLink *l, unsigned int type, unsigned int dlci, unsigned int x)
    __asm__("FUN_0815df0c");

void SermuxLink_RecvCtrl(struct SermuxLink *l, unsigned int type, unsigned int dlci, unsigned int x)
{
    unsigned int ctrl;
    unsigned int y = 0;
    struct SermuxChan *ch;
    unsigned int i;

    ctrl = l->frame[2] & 0xef;
    if (l->f34 > 7)
        y = l->hdr[4] & 0xfd;
    ch = 0;
    if (dlci != 0)
        for (i = 1; i <= 4; i++)
            if (l->mux->chan[i] != 0 && l->mux->chan[i]->dlci == dlci)
                ch = l->mux->chan[i];
    switch (type) {
    case 0x63:
        if (l->state == 1 && dlci == (l->frame[1] >> 2)) {
            switch (ctrl) {
            case 0x2f:
                l->state = 2;
                if (dlci == 0) {
                    if (l->mux->version != 0)
                        SermuxLink_SetState(l, 5);
                    else if (Sermux_SendVersion(l, 0, 4, 3) == 0)
                        SermuxLink_SetState(l, 2);
                } else if (ch != 0)
                    MuxChan_SetF64(ch, 5);
                break;
            case 0x43:
                l->state = 2;
                if (dlci == 0)
                    SermuxLink_SetState(l, 7);
                else if (ch != 0)
                    MuxChan_SetF64(ch, 7);
                break;
            }
        }
        break;
    case 0x0f:
        if (l->state == 1)
            switch (ctrl) {
            case 0x2f:
            case 0x43:
                l->state = 2;
            }
        if (dlci == 0)
            SermuxLink_SetState(l, 7);
        else if (ch != 0)
            MuxChan_SetF64(ch, 7);
        break;
    case 0xef:
        if (l->state == 1 && ctrl == 0xef && x == y)
            l->state = 2;
        break;
    }
}
