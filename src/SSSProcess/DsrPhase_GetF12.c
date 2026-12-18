/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct DsrPhaseData {
    char pad0[12];
    int f12;
};

int DsrPhase_GetF12(struct DsrPhaseData *d) __asm__("FUN_0810c8d4");

int DsrPhase_GetF12(struct DsrPhaseData *d)
{
    return d->f12;
}
