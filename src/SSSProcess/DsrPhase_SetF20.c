/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct DsrPhaseData {
    char pad0[20];
    int f20;
};

void DsrPhase_SetF20(struct DsrPhaseData *d, int v) __asm__("FUN_0810b9ac");

void DsrPhase_SetF20(struct DsrPhaseData *d, int v)
{
    d->f20 = v;
}
