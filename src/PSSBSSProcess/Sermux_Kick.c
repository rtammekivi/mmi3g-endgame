/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MuxChan;

struct Sermux {
    void *owner;
    struct MuxChan *chan[5];
    unsigned int next;
    char pad1c[0x174 - 0x1c];
    unsigned char rx[0xbc];
    void (*cb)(void *owner, unsigned char *p, unsigned int len);
};

int MuxChan_Transmit(struct MuxChan *c, unsigned char *out, int *outlen) __asm__("FUN_0815d6c8");
void Sermux_GetFlowState(void *p, unsigned int len, int cmd, unsigned char *out) __asm__("FUN_0815e66a");

void Sermux_Kick(struct Sermux *m) __asm__("FUN_0815e6a0");

void Sermux_Kick(struct Sermux *m)
{
    unsigned char flow[192];
    int len;
    unsigned int i = m->next;
    int k;
    unsigned int r;
    struct MuxChan *c;

    if (i > 4)
        i = 1;
    k = 4;
    do {
        c = m->chan[i];
        if (c == 0) {
            if (++i > 4)
                i = 1;
            k--;
        } else {
            len = 0xbb;
            r = MuxChan_Transmit(c, m->rx, &len);
            switch (r) {
            case 0:
                Sermux_GetFlowState(m->rx, len, 1, flow);
                m->cb(m->owner, m->rx, len);
                break;
            case 1:
                i++;
                k--;
                break;
            case 2:
                i++;
                k = 4;
                break;
            }
            if (i > 4)
                i = 1;
        }
    } while (k != 0);
    m->next = i;
}
