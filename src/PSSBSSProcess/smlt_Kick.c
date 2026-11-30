/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_state {
    int f0;
    unsigned char state;
};

struct smlt {
    char pad[32];
    struct smlt_state *st;
    int f24;
    unsigned char busy;
    char pad29[3];
    int sending;
};

void smlt_Next(struct smlt *t) __asm__("FUN_080b402c");

int smlt_Kick(struct smlt *t) __asm__("FUN_080b40ec");

int smlt_Kick(struct smlt *t)
{
    unsigned char st = t->st->state;

    if (st == 1) {
        if (t->busy == 0)
            return 0;
        t->sending = st;
        smlt_Next(t);
    }
    return 2;
}
