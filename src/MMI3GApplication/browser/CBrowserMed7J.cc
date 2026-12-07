/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

struct BrowserMed7Args {
    int m_[8];
};

void cb083abbdc() __asm__("FUN_083abbdc");
void cb083abd78() __asm__("FUN_083abd78");
void cb083abdac() __asm__("FUN_083abdac");
void cb083abcec() __asm__("FUN_083abcec");
void cb083abd44() __asm__("FUN_083abd44");
void cb083abcb8() __asm__("FUN_083abcb8");
void cb083abde0() __asm__("FUN_083abde0");
void cb083abe18() __asm__("FUN_083abe18");
void cb083abc10() __asm__("FUN_083abc10");
void cb083abc44() __asm__("FUN_083abc44");
void cb083abc84() __asm__("FUN_083abc84");

int create083abe50(int a, void (*b)(), void *c, void (*d)(), void (*e)(), BrowserMed7Args f, void *g) __asm__("FUN_08a00d6c");
void reg083abe50a(int h, void (*cb)(), void *c) __asm__("FUN_08a019e0");
void reg083abe50b(int h, void (*cb)(), void *c) __asm__("FUN_08a01a1c");
void reg083abe50c(int h, void (*cb)(), void *c) __asm__("FUN_08a00bf8");
void reg083abe50d(int h, void (*cb)(), void *c) __asm__("FUN_08a0194c");
void reg083abe50e(int h, void (*cb)(), void *c) __asm__("FUN_08a0198c");
void reg083abe50f(int h, void (*cb)(), void *c) __asm__("FUN_08a01a78");
void reg083abe50g(int h, void (*cb)(), void *c) __asm__("FUN_08a01868");
void reg083abe50h(int h, void (*cb)(), void *c) __asm__("FUN_08a0182c");

int f083abe50(int *self, int a, BrowserMed7Args args) __asm__("FUN_083abe50");

int f083abe50(int *self, int a, BrowserMed7Args args)
{
    self[0] = a;
    self[2] = create083abe50(0, cb083abbdc, self, cb083abd78, cb083abdac, args, self);
    if (self[2]) {
        reg083abe50a(self[2], cb083abcec, self);
        reg083abe50b(self[2], cb083abd44, self);
        reg083abe50c(self[2], cb083abcb8, self);
        reg083abe50d(self[2], cb083abde0, self);
        reg083abe50e(self[2], cb083abe18, self);
        reg083abe50f(self[2], cb083abc10, self);
        reg083abe50g(self[2], cb083abc44, self);
        reg083abe50h(self[2], cb083abc84, self);
    }
    return self[2];
}
