/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;

int smlt_Reset(struct smlt *t, int how) __asm__("FUN_080b3d28");

int smlt_Stop(struct smlt *t) __asm__("FUN_080b3dd4");

int smlt_Stop(struct smlt *t)
{
    return smlt_Reset(t, 4);
}
