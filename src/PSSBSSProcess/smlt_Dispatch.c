/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_sink {
    int f0;
    int f4;
    int f8;
    void (*fn)(struct smlt_sink *s, void *ev);
};

struct smlt_owner {
    char pad[0x42c];
    struct smlt_sink *sink;
};

struct smlt_ev {
    int f0;
    struct smlt_owner *owner;
};

void smlt_Dispatch(struct smlt_ev *ev) __asm__("FUN_080b3ab4");

void smlt_Dispatch(struct smlt_ev *ev)
{
    struct smlt_sink *s = ev->owner->sink;

    s->fn(s, ev);
}
