/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
void snd(char *, char *) __asm__("FUN_08093164");

extern char g091a9168[] __asm__("d_09a31390");
void a091a9168(char *) __asm__("FUN_091a5e90");
void b091a9168(char *) __asm__("FUN_089624f8");
void c091a9168(char *) __asm__("FUN_08961f24");
void d091a9168(char *) __asm__("FUN_091a5d98");
void e091a9168(char *) __asm__("FUN_091a5f1c");
void f091a9168(char *self) __asm__("FUN_091a9168");
void f091a9168(char *self)
{
    a091a9168(self + 4);
    b091a9168(self + 16);
    c091a9168(self + 36);
    char **p88 = (char **)(self + 88);
    *p88 = g091a9168;
    d091a9168(self + 100);
    e091a9168(self + 0x88);
}

char *mk091c12ec(char *, int) __asm__("FUN_091c0fd4");
struct D091c12ec {
    char x[72];
    char c;
    void setC(const char &v) { c = v; }
};
void f091c12ec(char *self, char v) __asm__("FUN_091c12ec");
void f091c12ec(char *self, char v)
{
    char *m = mk091c12ec(self, 13);
    ((D091c12ec *)(m + 56))->setC(v);
    snd(self, m);
}
