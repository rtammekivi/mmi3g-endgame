/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:          _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8IntListLC1Ei=0x080728b0 _ZN8IntListLD1Ev=0x080728e0 */
struct IntListL {
    int d[4];
    IntListL(int cap);
    ~IntListL();
    void insert(int index, int n, const int *values) __asm__("FUN_0806dee8");
};
extern const int tab081e88b8[] __asm__("d_094123dc");
extern char glob081e88b8[] __asm__("d_09a76580");
int on081e88b8(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081e88b8(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081e88b8(void *o, int on) __asm__("FUN_081e88b8");
void f081e88b8(void *o, int on)
{
    IntListL l(2);
    l.insert(0, 2, tab081e88b8);
    if (!on)
        on081e88b8(glob081e88b8, l, o);
    else
        off081e88b8(glob081e88b8, l, o);
}

extern const int tab081ea790[] __asm__("d_09413374");
extern char glob081ea790[] __asm__("d_09a76700");
int on081ea790(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081ea790(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081ea790(void *o, int on) __asm__("FUN_081ea790");
void f081ea790(void *o, int on)
{
    IntListL l(2);
    l.insert(0, 2, tab081ea790);
    if (!on)
        on081ea790(glob081ea790, l, o);
    else
        off081ea790(glob081ea790, l, o);
}

extern const int tab081eb708[] __asm__("d_094137dc");
extern char glob081eb708[] __asm__("d_09a76650");
int on081eb708(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081eb708(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081eb708(void *o, int on) __asm__("FUN_081eb708");
void f081eb708(void *o, int on)
{
    IntListL l(4);
    l.insert(0, 4, tab081eb708);
    if (!on)
        on081eb708(glob081eb708, l, o);
    else
        off081eb708(glob081eb708, l, o);
}

extern const int tab081eccec[] __asm__("d_09414190");
extern char glob081eccec[] __asm__("d_09a76670");
int on081eccec(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081eccec(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081eccec(void *o, int on) __asm__("FUN_081eccec");
void f081eccec(void *o, int on)
{
    IntListL l(11);
    l.insert(0, 11, tab081eccec);
    if (!on)
        on081eccec(glob081eccec, l, o);
    else
        off081eccec(glob081eccec, l, o);
}

extern const int tab081ef72c[] __asm__("d_09414dec");
extern char glob081ef72c[] __asm__("d_09a7688c");
int on081ef72c(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081ef72c(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081ef72c(void *o, int on) __asm__("FUN_081ef72c");
void f081ef72c(void *o, int on)
{
    IntListL l(9);
    l.insert(0, 9, tab081ef72c);
    if (!on)
        on081ef72c(glob081ef72c, l, o);
    else
        off081ef72c(glob081ef72c, l, o);
}

extern const int tab081f0300[] __asm__("d_0941505c");
extern char glob081f0300[] __asm__("d_09a768f0");
int on081f0300(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081f0300(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081f0300(void *o, int on) __asm__("FUN_081f0300");
void f081f0300(void *o, int on)
{
    IntListL l(4);
    l.insert(0, 4, tab081f0300);
    if (!on)
        on081f0300(glob081f0300, l, o);
    else
        off081f0300(glob081f0300, l, o);
}

extern const int tab081f1524[] __asm__("d_0941583c");
extern char glob081f1524[] __asm__("d_09a7692c");
int on081f1524(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081f1524(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081f1524(void *o, int on) __asm__("FUN_081f1524");
void f081f1524(void *o, int on)
{
    IntListL l(6);
    l.insert(0, 6, tab081f1524);
    if (!on)
        on081f1524(glob081f1524, l, o);
    else
        off081f1524(glob081f1524, l, o);
}

extern const int tab081f53d0[] __asm__("d_0941714c");
extern char glob081f53d0[] __asm__("d_09a76afc");
int on081f53d0(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081f53d0(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081f53d0(void *o, int on) __asm__("FUN_081f53d0");
void f081f53d0(void *o, int on)
{
    IntListL l(3);
    l.insert(0, 3, tab081f53d0);
    if (!on)
        on081f53d0(glob081f53d0, l, o);
    else
        off081f53d0(glob081f53d0, l, o);
}

extern const int tab081f869c[] __asm__("d_09418798");
extern char glob081f869c[] __asm__("d_09a76cc8");
int on081f869c(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081f869c(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081f869c(void *o, int on) __asm__("FUN_081f869c");
void f081f869c(void *o, int on)
{
    IntListL l(2);
    l.insert(0, 2, tab081f869c);
    if (!on)
        on081f869c(glob081f869c, l, o);
    else
        off081f869c(glob081f869c, l, o);
}
