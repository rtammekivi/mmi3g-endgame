/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MuxChan {
    char pad0[0x60];
    unsigned int dlci;
};

struct Sermux {
    void *owner;
    struct MuxChan *chan[5];
    int f18;
    unsigned int version;
};

struct SermuxLink {
    struct Sermux *mux;
};

void SermuxLink_RecvCtrl(struct SermuxLink *l, unsigned int type, unsigned int dlci, unsigned int x)
    __asm__("FUN_0815df0c");
void MuxChan_SetRemoteMSC(struct MuxChan *c, unsigned char msc) __asm__("FUN_0815d530");
void MuxChan_SetState(struct MuxChan *c, unsigned char state) __asm__("FUN_0815d57c");
int MuxChan_HasTxData(struct MuxChan *c) __asm__("FUN_0815d98c");
void MuxChan_SetF64(struct MuxChan *c, int v) __asm__("FUN_0815d58e");
int Sermux_QueueCtrl(struct SermuxLink *l, unsigned char *data, unsigned int n) __asm__("FUN_0815de68");
void SermuxLink_SetState(struct SermuxLink *l, int state) __asm__("FUN_0815ded8");

int SermuxLink_ParseCtrl(struct SermuxLink *l, unsigned char *buf, int len, int *kick) __asm__("FUN_0815e064");

int SermuxLink_ParseCtrl(struct SermuxLink *l, unsigned char *buf, int len, int *kick)
{
    int ret = 0;
    unsigned int n;
    int cr;
    int ctrl;
    unsigned int i;
    unsigned int v;
    int k;
    unsigned int m;
    unsigned int c;

    *kick = 0;
    while (len > 0) {
        n = (buf[1] >> 1) + 2;
        len -= n;
        if (len < 0)
            break;
        ctrl = buf[0];
        if (ctrl & 2)
            cr = 1;
        else
            cr = 0;
        ctrl &= 0xfd;
        if (cr == 0)
            SermuxLink_RecvCtrl(l, 0xef, 0, ctrl);
        switch (ctrl) {
        case 0xe1: {
            unsigned char *p = buf;
            unsigned int dlci;
            struct MuxChan *ch;

            dlci = p[2] >> 2;
            if (dlci != 0) {
                ch = 0;
                for (i = 1; i <= 4; i++)
                    if (l->mux->chan[i] != 0 && l->mux->chan[i]->dlci == dlci)
                        ch = l->mux->chan[i];
                if (ch != 0) {
                    if (cr == 0)
                        MuxChan_SetRemoteMSC(ch, p[3]);
                    else {
                        MuxChan_SetState(ch, p[3]);
                        if (!(p[3] & 2))
                            *kick = MuxChan_HasTxData(ch);
                        ret = Sermux_QueueCtrl(l, buf, n);
                    }
                }
            }
            break;
        }
        case 0x11:
        case 0x41:
        case 0x81:
            break;
        case 0x21:
            if (cr != 0) {
                if (buf[2] == 8) {
                    v = 0;
                    m = 1;
                    for (k = 2; k >= 0; k--) {
                        c = buf[15 + k];
                        if (c != 0) {
                            v += (c - '0') * m;
                            m *= 10;
                        }
                    }
                    if (v > 1) {
                        ret = Sermux_QueueCtrl(l, buf, n);
                        if (ret == 0) {
                            if (v <= 2)
                                l->mux->version = v;
                            else
                                l->mux->version = 3;
                            SermuxLink_SetState(l, 5);
                        }
                    } else
                        SermuxLink_SetState(l, 4);
                }
            } else
                SermuxLink_SetState(l, 3);
            break;
        case 0xc1:
            for (i = 1; i <= 4; i++)
                if (l->mux->chan[i] != 0)
                    MuxChan_SetF64(l->mux->chan[i], 0);
            SermuxLink_SetState(l, 0);
            break;
        default:
            len = -1;
        }
        buf += n;
        if (ret != 0)
            break;
    }
    if (len != 0)
        ret = 1;
    return ret;
}
