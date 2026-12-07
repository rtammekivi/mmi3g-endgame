/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN3ObjD1Ev=0x08084da2 */

struct Obj {
    ~Obj();
    int m_[2];
};

void a089b9960(char *a) __asm__("FUN_0807dd08");
int b089b9960(char *a, char *s) __asm__("FUN_089b9944");
Obj c089b9960(char *p) __asm__("FUN_08368b20");
int d089b9960(char *self, int b, const Obj &o, char *a, const int &x, const int &y) __asm__("FUN_08523a8c");
void e089b9960(char *a) __asm__("FUN_0807a1cc");
void f089b9960(char *a) __asm__("FUN_0807d524");

void g089b9960(char *self) __asm__("FUN_089b9960");
void g089b9960(char *self)
{
    if (*(int *)(self + 24)) {
        char a[24];
        a089b9960(a);
        b089b9960(a + 4, self + 28);
        unsigned char b = self[44];
        d089b9960(self, b, c089b9960(self + 28), a, 0, 3);
        e089b9960(a);
        f089b9960(a);
    }
}
