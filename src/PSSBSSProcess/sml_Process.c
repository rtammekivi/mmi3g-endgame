/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sml;

struct sml_event {
    unsigned char type;
    unsigned short code;
    struct sml *s;
    char pad8[64];
};

struct sml_cfg {
    char pad0[12];
    void (*notify)(struct sml_cfg *cfg, struct sml_event *e);
};

struct smlt;

struct sml {
    char pad0[96];
    unsigned char phase;
    unsigned char tgt;
    unsigned char flags;
    char pad99[0x40c - 99];
    struct smlt *transports[8];
    struct sml_cfg *cfg;
};

int smlc_Suspend(void) __asm__("FUN_080c4da4");
int smlt_Abort(struct smlt *t) __asm__("FUN_080b3b44");

int sml_Process(struct sml *s) __asm__("FUN_080b31e4");

int sml_Process(struct sml *s)
{
    struct sml_event e;
    int r;

    if (s == 0)
        return 18;
    if (s->phase == 2) {
        r = smlc_Suspend();
        if (r != 2)
            return r;
        smlt_Abort(s->transports[s->tgt]);
        return 0;
    }
    if (s->phase == 3 || s->phase == 1) {
        if (s->phase == 1) {
            s->tgt = 1;
            s->phase = 0;
        } else if (s->phase == 3) {
            if (s->flags & 1) {
                smlt_Abort(s->transports[s->tgt]);
                s->phase = 4;
            } else
                s->phase = 0;
        }
        e.type = 14;
        e.s = s;
        e.code = 200;
        s->cfg->notify(s->cfg, &e);
        return 0;
    }
    if (s->phase == 4)
        return 19;
    return 1;
}
