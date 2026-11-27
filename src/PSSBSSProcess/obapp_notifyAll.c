/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

struct obapp_nev;

struct obapp_nh {
    unsigned char f0[8];
    void (*cb)(struct obapp_nev *ev);
    unsigned char fc[0x60 - 12];
    int f60;
    unsigned char f64;
};

struct obapp_nev {
    unsigned char state;
    unsigned char f1[3];
    struct obapp_nh *owner;
    unsigned char f8[0x26c - 8];
};

struct obapp_nent {
    unsigned char f0[0x2b4];
    struct obapp_nev ev;
    unsigned char f520[0x650 - 0x520];
    struct obapp_nh *h[7];
};

void obapp_notifyAll(struct obapp_nent *e, unsigned char st) __asm__("FUN_08224270");

void obapp_notifyAll(struct obapp_nent *e, unsigned char st)
{
    struct obapp_nev ev;
    unsigned char i;

    e->ev.state = st;
    e->ev.owner = 0;
    e->ev.f1[0] = 0;
    memcpy(&ev, &e->ev, sizeof ev);
    for (i = 0; i < 7; i++) {
        struct obapp_nh **hp = &e->h[i];
        struct obapp_nh *h = *hp;

        if (__builtin_expect(h != 0, 0)) {
            h->f60 = -1;
            ev.owner = h;
            if (st == 12 && (unsigned char)((*hp)->f64 - 1) < 2) {
                (*hp)->f64 = 0;
                (*hp)->cb(&ev);
            } else if (st == 11 && e->h[i]->f64 == 1) {
                e->h[i]->f64 = 2;
                e->h[i]->cb(&ev);
            }
        }
    }
}
