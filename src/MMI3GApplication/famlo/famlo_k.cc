/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int find08068f70(char *l, const short &k) __asm__("FUN_08068c70");
int *at08068f70(char *l, int i) __asm__("FUN_08068438");
int f08068f70(char *p, short k) __asm__("FUN_08068f70");
int f08068f70(char *p, short k)
{
    int r = 0;
    int i = find08068f70(p + 20, k);
    if (i != -1)
        r = at08068f70(p + 20, i)[1];
    return r;
}

int find08090140(char *l, const short &k) __asm__("FUN_080900fc");
int *at08090140(char *l, int i) __asm__("FUN_0808ed84");
int f08090140(char *p, short k) __asm__("FUN_08090140");
int f08090140(char *p, short k)
{
    int r = 0;
    int i = find08090140(p + 92, k);
    if (i != -1)
        r = at08090140(p + 92, i)[1];
    return r;
}

int find08090388(char *l, const short &k) __asm__("FUN_08090344");
int *at08090388(char *l, int i) __asm__("FUN_0808efb4");
int f08090388(char *p, short k) __asm__("FUN_08090388");
int f08090388(char *p, short k)
{
    int r = 0;
    int i = find08090388(p + 64, k);
    if (i != -1)
        r = at08090388(p + 64, i)[1];
    return r;
}

int find080972d0(char *l, const short &k) __asm__("FUN_0809728c");
int *at080972d0(char *l, int i) __asm__("FUN_08096c14");
int f080972d0(char *p, short k) __asm__("FUN_080972d0");
int f080972d0(char *p, short k)
{
    int r = 0;
    int i = find080972d0(p + 32, k);
    if (i != -1)
        r = at080972d0(p + 32, i)[1];
    return r;
}
