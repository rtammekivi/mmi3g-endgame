/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct P08395a4c { int w[8]; };
struct M08395a4c { char h[56]; P08395a4c p; };
M08395a4c *mk08395a4c(void *a, int n) __asm__("FUN_083953f0");
void post08395a4c(void *a, M08395a4c *m) __asm__("FUN_08093164");
void f08395a4c(void *a, const int *b, const int *c, int d) __asm__("FUN_08395a4c");
void f08395a4c(void *a, const int *b, const int *c, int d)
{
    M08395a4c *m = mk08395a4c(a, 24);
    P08395a4c *p = &m->p;
    p->w[0] = *b;
    p->w[1] = *c;
    p->w[4] = d;
    post08395a4c(a, m);
}

struct P0844a3a4 { int w[8]; };
struct M0844a3a4 { char h[56]; P0844a3a4 p; };
M0844a3a4 *mk0844a3a4(void *a, int n) __asm__("FUN_0844a198");
void post0844a3a4(void *a, M0844a3a4 *m) __asm__("FUN_08093164");
void f0844a3a4(void *a, const int *b, const int *c, int d) __asm__("FUN_0844a3a4");
void f0844a3a4(void *a, const int *b, const int *c, int d)
{
    M0844a3a4 *m = mk0844a3a4(a, 10);
    P0844a3a4 *p = &m->p;
    p->w[1] = *b;
    p->w[2] = *c;
    p->w[3] = d;
    post0844a3a4(a, m);
}

struct P0844cde4 { int w[8]; };
struct M0844cde4 { char h[56]; P0844cde4 p; };
M0844cde4 *mk0844cde4(void *a, int n) __asm__("FUN_0844ccb4");
void post0844cde4(void *a, M0844cde4 *m) __asm__("FUN_08093164");
void f0844cde4(void *a, const int *b, const int *c, int d) __asm__("FUN_0844cde4");
void f0844cde4(void *a, const int *b, const int *c, int d)
{
    M0844cde4 *m = mk0844cde4(a, 4);
    P0844cde4 *p = &m->p;
    p->w[3] = *b;
    p->w[4] = *c;
    p->w[5] = d;
    post0844cde4(a, m);
}
