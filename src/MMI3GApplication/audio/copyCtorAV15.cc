/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN5S1167C1ERKS_=0x09116790 _ZN3StrC1ERKS_=0x08078b38 */
struct Str {
    int p;
    Str(const Str &);
};
struct S1167 {
    char c0;
    int i4;
    int i8;
    Str s;
    char c16;
    S1167(const S1167 &o);
};
S1167::S1167(const S1167 &o) : c0(o.c0), i4(o.i4), i8(o.i8), s(o.s), c16(o.c16) {}

extern "C" {
void F_FUN_08078b38(char *, char *) __asm__("FUN_08078b38");
void FUN_090e4e48(char *a, char *b) { *(int *)a = *(int *)b; F_FUN_08078b38(a + 4, b + 4); *(char *)(a + 8) = *(char *)(b + 8); }
void FUN_090e4e00(char *a, char *b) { *(int *)a = *(int *)b; F_FUN_08078b38(a + 4, b + 4); *(short *)(a + 8) = *(short *)(b + 8); F_FUN_08078b38(a + 12, b + 12); *(int *)(a + 16) = *(int *)(b + 16); }
}
