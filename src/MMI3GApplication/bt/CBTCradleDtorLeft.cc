/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern char vtA0898cbbc[] __asm__("d_096fe7a8");
extern char vtB0898cbbc[] __asm__("d_096fe848");
extern char vtC0898cbbc[] __asm__("d_096fe85c");
extern char vtD0898cbbc[] __asm__("d_096fe870");
void a0898cbbc(char *p, char *q) __asm__("FUN_08390884");
void b0898cbbc(char *p) __asm__("FUN_083907e4");
void c0898cbbc(char *p) __asm__("FUN_08f7fcc8");
struct Str0898cbbc {
    char *m_p;
    char *c_str() const { return m_p + 17; }
};
void del0898cc44(void *p) __asm__("FUN_0807e414");

void f0898cc44(char *p) __asm__("FUN_0898cc44");
void f0898cc44(char *p)
{
    *(char **)p = vtA0898cbbc;
    *(char **)(p + 16) = vtB0898cbbc;
    *(char **)(p + 32) = vtC0898cbbc;
    *(char **)(p + 48) = vtD0898cbbc;
    char *h = *(char **)(p + 124 + 48);
    if (h) {
        a0898cbbc(h, p);
        b0898cbbc(((Str0898cbbc *)(p + 64))->c_str());
    }
    c0898cbbc(p);
    del0898cc44(p);
}
