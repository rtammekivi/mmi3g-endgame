/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);

extern char v0_08831544[] __asm__("d_0965fdf4");
extern char v1_08831544[] __asm__("d_0965fea4");
extern char v2_08831544[] __asm__("d_0965fee8");
extern char v3_08831544[] __asm__("d_0965ff00");
extern char v4_08831544[] __asm__("d_0965ffcc");
extern char v5_08831544[] __asm__("d_0965ffe4");
extern char v6_08831544[] __asm__("d_09660008");
extern char v7_08831544[] __asm__("d_09660020");
extern char v8_08831544[] __asm__("d_09660034");
extern char v9_08831544[] __asm__("d_09660108");
extern char va_08831544[] __asm__("d_09660120");
extern char vb_08831544[] __asm__("d_09660198");
void g1_08831544(char *) __asm__("FUN_0804d504");
void g2_08831544(char *) __asm__("FUN_0808588c");
void g3_08831544(char *) __asm__("FUN_0804d4b0");
void g4_08831544(char *) __asm__("FUN_08094ab4");
void g5_08831544(char *) __asm__("FUN_08643568");
void g6_08831544(char *) __asm__("FUN_091382d0");
void g7_08831544(char *) __asm__("FUN_086c0778");
void g8_08831544(char *) __asm__("FUN_086b26f4");

void d08831714(char *self) __asm__("FUN_08831714");
void d08831714(char *self)
{
    char *s2 = self + 76;
    char *s8 = self + 0x13c;
    *(char **)self = v0_08831544;
    *(char **)(self + 4) = v1_08831544;
    *(char **)(self + 20) = v2_08831544;
    *(char **)(self + 32) = v3_08831544;
    *(char **)(self + 48) = v4_08831544;
    *(char **)(self + 60) = v5_08831544;
    *(char **)s2 = v6_08831544;
    s2 += 12;
    *(char **)s2 = v7_08831544;
    register int k __asm__("r0") = 0x118;
    *(char **)(self + k) = v8_08831544;
    k += 16;
    *(char **)(self + k) = v9_08831544;
    k += 12;
    *(char **)(self + k) = va_08831544;
    k += 16;
    *(char **)(self + k) = vb_08831544;
    char *p = *(char **)(s8 + 20);
    if (p) {
        (*(void (**)(char *))(*(char **)p + 0x194))(p);
        *(char **)(s8 + 20) = 0;
    }
    g1_08831544(self + 0x21c);
    g1_08831544(self + 0x20c);
    g2_08831544(self + 0x1fc);
    g3_08831544(self + 0x1ec);
    g4_08831544(self + 0x1b0);
    g5_08831544(self + 0x154);
    g6_08831544(self + 0x134);
    g7_08831544(self + 0x118);
    g8_08831544(self);
}
