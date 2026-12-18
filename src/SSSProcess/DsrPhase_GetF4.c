/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct DsrPhaseData {
    char pad0[4];
    int f4;
};

int DsrPhase_GetF4(struct DsrPhaseData *d) __asm__("FUN_0810b4cc");

int DsrPhase_GetF4(struct DsrPhaseData *d)
{
    return d->f4;
}
