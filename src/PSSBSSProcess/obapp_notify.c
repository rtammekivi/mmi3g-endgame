/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

struct obapp_nev;

struct obapp_nh {
    unsigned char f0[8];
    void (*cb)(struct obapp_nev *ev);
    unsigned char fc[100 - 12];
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
};

void obapp_notify(struct obapp_nent *e, unsigned char st) __asm__("FUN_08224208");

void obapp_notify(struct obapp_nent *e, unsigned char st)
{
    struct obapp_nev ev;

    e->ev.state = st;
    memcpy(&ev, &e->ev, sizeof ev);
    if (st > 8) {
        if ((unsigned char)(st - 13) < 2)
            e->ev.owner->f64 = 0;
        e->ev.owner = 0;
    }
    ev.state = st;
    ev.owner->cb(&ev);
}
