/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxPort {
    int id;
    int open;
    char name[48];
    int pending;
};

struct SermuxCfg {
    char pad0[36];
    void *param;
    int port;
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
    int connecting;
    int nports;
    unsigned int nmux;
    unsigned int cur;
    int retries;
    char pad520[0x524 - 0x520];
    struct SermuxCfg *cfg;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int Sermux_OpenPort(void *mux, int port, void *param) __asm__("FUN_0815e58c");
int Sermux_GetPortState(void *mux, int port) __asm__("FUN_0815e630");
unsigned char Sermux_CalcFCS(const unsigned char *p, int len) __asm__("FUN_0815d17c");
int writeNetAccessIO(void *io, const void *buf, int len, int *written) __asm__("FUN_08154600");

extern const unsigned char sermux_closeDown[8] __asm__("d_0834a8b6");

void sNetAccess_OpenSermuxPorts(struct NetAccess *n) __asm__("FUN_081509e4");

void sNetAccess_OpenSermuxPorts(struct NetAccess *n)
{
    struct Sermux *sm = &n->sermux;
    unsigned char frame[8];
    int written = 0;
    int i = 0;
    int found;

    memcpy(frame, sermux_closeDown, 8);
    if (n->cur > n->nmux)
        return;
    if (n->connecting == 0) {
        if (n->cur == 0) {
            Sermux_OpenPort(sm->mux, 0, 0);
        } else {
            found = 0;
            while (found == 0 && n->cfg[i].param != 0) {
                found = n->cur - 1 == n->cfg[i].port;
                if (found)
                    break;
                i++;
            }
            Sermux_OpenPort(sm->mux, n->cur, n->cfg[i].param);
        }
        n->connecting = 1;
        n->retries = 0;
    }
    if (Sermux_GetPortState(sm->mux, n->cur) == 5) {
        if (n->cur != 0)
            n->port[n->cur].open = 1;
        n->connecting = 0;
        n->nports = n->cur;
        n->cur++;
        return;
    }
    if (++n->retries == 200) {
        frame[6] = Sermux_CalcFCS(frame + 1, 3);
        writeNetAccessIO(n->io, frame, 8, &written);
    }
    if (n->retries == 300) {
        n->cur = 0;
        n->nports = 0;
        n->connecting = 0;
    }
}
