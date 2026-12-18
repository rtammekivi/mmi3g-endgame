/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();
int FUN_08113498();
int FUN_08113748();
void FUN_08049454_v() __asm__("FUN_08049454");
void FUN_08113498_v() __asm__("FUN_08113498");
void FUN_08113748_v() __asm__("FUN_08113748");

void DsrPhase_2606(int a0) __asm__("FUN_0810f76c");

void DsrPhase_2606(int a0)
{
    int t3;
    FUN_08113748_v(a0);
    FUN_08113498_v(a0);
    t3 = F(a0, 80, int);
    if ((F(a0, 80, int) == 0))
        goto L2;
    FUN_08049454_v(t3);
    F(a0, 80, int) = 0;
L2:
    ;
}
