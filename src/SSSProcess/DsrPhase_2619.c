/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08110188();
void FUN_08110188_v() __asm__("FUN_08110188");

void DsrPhase_2619(int a0) __asm__("FUN_081103f4");

void DsrPhase_2619(int a0)
{
    if ((a0 == 0))
        goto L2;
    FUN_08110188_v((a0 + 4));
    F(a0, 0, char) = 0;
L2:
    ;
}
