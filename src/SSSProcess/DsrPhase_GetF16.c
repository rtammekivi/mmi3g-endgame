/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct DsrPhaseData {
    char pad0[16];
    int f16;
};

int DsrPhase_GetF16(struct DsrPhaseData *d) __asm__("FUN_0810b914");

int DsrPhase_GetF16(struct DsrPhaseData *d)
{
    return d->f16;
}
