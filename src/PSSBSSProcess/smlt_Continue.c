/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;

struct smlt_ev {
    int f0;
    int f4;
    struct smlt *t;
};

int smlt_Flush(struct smlt *t) __asm__("FUN_080b3e04");
void smlt_Next(struct smlt *t) __asm__("FUN_080b402c");

void smlt_Continue(struct smlt_ev *ev) __asm__("FUN_080b4120");

void smlt_Continue(struct smlt_ev *ev)
{
    struct smlt *t = ev->t;

    if (smlt_Flush(t) != 2)
        smlt_Next(t);
}
