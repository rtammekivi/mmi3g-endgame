/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1WD1Ev=0x08609ae0 */
void hbAssert(int line, const char *s) __asm__("FUN_08084cfc");

struct W {
    ~W();
    int cmp(const W &w) const __asm__("FUN_08609cf4");
    char m_[12];
};

W get0860c530(char *s) __asm__("FUN_08609eac");
W a0860c530(char *o) __asm__("FUN_086762cc");
W b0860c530(char *o) __asm__("FUN_08676234");
char *o0860c530() __asm__("FUN_08681224");
extern const W w1_0860c530 __asm__("d_09ce4d08");
extern const W w2_0860c530 __asm__("d_09ce4c08");
extern const W w3_0860c530 __asm__("d_09ce4e1c");
extern const char se0860c530[] __asm__("s_095a59a4");

int f0860c530(char *self, char *x) __asm__("FUN_0860c530");
int f0860c530(char *self, char *x)
{
    W w = get0860c530(x);
    char *o = o0860c530();
    if (w.cmp(w1_0860c530))
        return 1;
    else if (w.cmp(w2_0860c530))
        return 4;
    else if (w.cmp(a0860c530(o)))
        return 8;
    else if (w.cmp(b0860c530(o)))
        return 16;
    else if (w.cmp(w3_0860c530))
        return 64;
    hbAssert(0x172f, se0860c530);
    return 0x800;
}
