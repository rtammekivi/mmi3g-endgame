/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);

extern char vt08988df8[] __asm__("d_096fcd48");
extern char vt08988df8b[] __asm__("d_096fcdb0");
extern char vt08988df8c[] __asm__("d_096fcdf0");
extern char vt08988df8d[] __asm__("d_096fce04");
extern char vt08988df8e[] __asm__("d_096fcfe0");
void g1_08988df8(char *) __asm__("FUN_08988d68");
void g2_08988df8(char *) __asm__("FUN_084bea9c");
void g3_08988df8(char *) __asm__("FUN_08988d90");
void g4_08988df8(char *) __asm__("FUN_08fdb1a8");
void g5_08988df8(char *) __asm__("FUN_080857fc");
void g6_08988df8(char *) __asm__("FUN_08f5b1f4");
void g7_08988df8(char *) __asm__("FUN_09141f10");

void d08988f1c(char *self) __asm__("FUN_08988f1c");
void d08988f1c(char *self)
{
    char *b = self + 0x174;
    char *c = self + 0x178;
    char *d = self + 0x188;
    *(char **)self = vt08988df8;
    *(char **)b = vt08988df8b;
    *(char **)c = vt08988df8c;
    *(char **)d = vt08988df8d;
    register int k __asm__("r0") = 0x198;
    *(char **)(self + k) = vt08988df8e;
    k += 16;
    char *p = *(char **)(self + k);
    if (p)
        (*(void (**)(char *, char *, int))(*(char **)p + 44))(p, b, 0);
    g1_08988df8(self + 0x1fc);
    g2_08988df8(self + 0x1e8);
    g3_08988df8(self + 0x1cc);
    g2_08988df8(self + 0x1bc);
    g4_08988df8(d);
    g5_08988df8(c);
    g6_08988df8(b);
    g7_08988df8(self);
}
