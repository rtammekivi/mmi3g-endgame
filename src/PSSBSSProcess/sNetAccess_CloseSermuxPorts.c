/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxPort {
    int id;
    int open;
    char name[48];
    int pending;
};

struct Sermux {
    char pad0[8];
    void *mux;
};

struct NetAccess {
    char pad0[0x5c];
    void *io;
    char pad60[0x3d4 - 0x60];
    struct Sermux sermux;
    struct SermuxPort port[5];
    int connected;
    int nports;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int Sermux_ClosePort(void *mux, int port) __asm__("FUN_0815e60c");
int Sermux_GetPortState(void *mux, int port) __asm__("FUN_0815e630");
unsigned char Sermux_CalcFCS(const unsigned char *p, int len) __asm__("FUN_0815d17c");
int writeNetAccessIO(void *io, const void *buf, int len, int *written) __asm__("FUN_08154600");

extern const unsigned char sermux_closeDown[8] __asm__("d_0834a8b6");

void sNetAccess_CloseSermuxPorts(struct NetAccess *n, int wait) __asm__("FUN_0814f17c");

void sNetAccess_CloseSermuxPorts(struct NetAccess *n, int wait)
{
    register int zero asm ("r8") = 0;
    int written = zero;
    struct Sermux *sm = &n->sermux;
    unsigned char frame[8];
    int state;
    int count;

    memcpy(frame, sermux_closeDown, 8);
    if (n->nports != 0) {
        if (wait == 1) {
            while (n->nports != 0) {
                Sermux_ClosePort(sm->mux, n->nports);
                state = Sermux_GetPortState(sm->mux, n->nports);
                count = 10;
                while (count != 0 && state != 0 && state != 7) {
                    StarRec_PAL_msleep(50);
                    state = Sermux_GetPortState(sm->mux, n->nports);
                    count--;
                }
                n->port[n->nports].open = 0;
                if (--n->nports == 0) {
                    frame[6] = Sermux_CalcFCS(frame + 1, 3);
                    writeNetAccessIO(n->io, frame, 8, &written);
                    n->connected = 0;
                }
            }
        } else {
            do {
                n->port[n->nports].open = 0;
                if (--n->nports == 0)
                    n->connected = 0;
            } while (n->nports != 0);
        }
    }
}
