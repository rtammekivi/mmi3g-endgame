/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:         _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8IntListLC1Ei=0x080728b0 _ZN8IntListLD1Ev=0x080728e0 */
struct IntListL {
    int d[4];
    IntListL(int cap);
    ~IntListL();
    void insert(int index, int n, const int *values) __asm__("FUN_0806dee8");
};
extern const int tab081e1de4[] __asm__("d_09410e00");
extern char glob081e1de4[] __asm__("d_09a763a8");
int on081e1de4(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081e1de4(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081e1de4(void *o, int on) __asm__("FUN_081e1de4");
void f081e1de4(void *o, int on)
{
    IntListL l(17);
    l.insert(0, 17, tab081e1de4);
    if (!on)
        on081e1de4(glob081e1de4, l, (char *)o + 172);
    else
        off081e1de4(glob081e1de4, l, (char *)o + 172);
}

extern const int tab081e6164[] __asm__("d_0941184c");
extern char glob081e6164[] __asm__("d_09a76518");
int on081e6164(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081e6164(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081e6164(void *o, int on) __asm__("FUN_081e6164");
void f081e6164(void *o, int on)
{
    IntListL l(2);
    l.insert(0, 2, tab081e6164);
    if (!on)
        on081e6164(glob081e6164, l, (char *)o + 168);
    else
        off081e6164(glob081e6164, l, (char *)o + 168);
}

extern const int tab081e7908[] __asm__("d_09412224");
extern char glob081e7908[] __asm__("d_09a76570");
int on081e7908(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081e7908(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081e7908(void *o, int on) __asm__("FUN_081e7908");
void f081e7908(void *o, int on)
{
    IntListL l(2);
    l.insert(0, 2, tab081e7908);
    if (!on)
        on081e7908(glob081e7908, l, (char *)o + 436);
    else
        off081e7908(glob081e7908, l, (char *)o + 436);
}

extern const int tab081e8ec4[] __asm__("d_094126d4");
extern char glob081e8ec4[] __asm__("d_09a76624");
int on081e8ec4(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081e8ec4(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081e8ec4(void *o, int on) __asm__("FUN_081e8ec4");
void f081e8ec4(void *o, int on)
{
    IntListL l(3);
    l.insert(0, 3, tab081e8ec4);
    if (!on)
        on081e8ec4(glob081e8ec4, l, (char *)o + 144);
    else
        off081e8ec4(glob081e8ec4, l, (char *)o + 144);
}

extern const int tab081f0aec[] __asm__("d_094152c4");
extern char glob081f0aec[] __asm__("d_09a7691c");
int on081f0aec(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081f0aec(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081f0aec(void *o, int on) __asm__("FUN_081f0aec");
void f081f0aec(void *o, int on)
{
    IntListL l(3);
    l.insert(0, 3, tab081f0aec);
    if (!on)
        on081f0aec(glob081f0aec, l, (char *)o + 204);
    else
        off081f0aec(glob081f0aec, l, (char *)o + 204);
}

extern const int tab081f2908[] __asm__("d_09416308");
extern char glob081f2908[] __asm__("d_09a769cc");
int on081f2908(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081f2908(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081f2908(void *o, int on) __asm__("FUN_081f2908");
void f081f2908(void *o, int on)
{
    IntListL l(13);
    l.insert(0, 13, tab081f2908);
    if (!on)
        on081f2908(glob081f2908, l, (char *)o + 388);
    else
        off081f2908(glob081f2908, l, (char *)o + 388);
}

extern const int tab081f4868[] __asm__("d_09416c40");
extern char glob081f4868[] __asm__("d_09a76a88");
int on081f4868(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081f4868(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081f4868(void *o, int on) __asm__("FUN_081f4868");
void f081f4868(void *o, int on)
{
    IntListL l(3);
    l.insert(0, 3, tab081f4868);
    if (!on)
        on081f4868(glob081f4868, l, (char *)o + 128);
    else
        off081f4868(glob081f4868, l, (char *)o + 128);
}

extern const int tab081f68e8[] __asm__("d_09417efc");
extern char glob081f68e8[] __asm__("d_09a76b78");
int on081f68e8(void *g, IntListL &l, void *o) __asm__("FUN_08e46494");
int off081f68e8(void *g, IntListL &l, void *o) __asm__("FUN_08e464d4");
void f081f68e8(void *o, int on) __asm__("FUN_081f68e8");
void f081f68e8(void *o, int on)
{
    IntListL l(12);
    l.insert(0, 12, tab081f68e8);
    if (!on)
        on081f68e8(glob081f68e8, l, (char *)o + 404);
    else
        off081f68e8(glob081f68e8, l, (char *)o + 404);
}
