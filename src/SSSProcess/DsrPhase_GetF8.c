/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct DsrPhaseData {
    char pad0[8];
    int f8;
};

int DsrPhase_GetF8(struct DsrPhaseData *d) __asm__("FUN_0810d93c");

int DsrPhase_GetF8(struct DsrPhaseData *d)
{
    return d->f8;
}
