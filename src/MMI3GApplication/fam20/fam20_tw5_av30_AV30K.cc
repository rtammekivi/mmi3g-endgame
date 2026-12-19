/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN3ObjD1Ev=0x08084da2 */

struct Obj {
    ~Obj();
    int m_[2];
};

void a08442040(char *a) __asm__("FUN_0807dd08");
int b08442040(char *a, char *s) __asm__("FUN_08441ba0");
Obj c08442040(char *p) __asm__("FUN_08368b20");
int d08442040(char *self, int b, const Obj &o, char *a, const int &x, const int &y) __asm__("FUN_08523a8c");
void e08442040(char *a) __asm__("FUN_0807a1cc");
void f08442040(char *a) __asm__("FUN_0807d524");

void g08442040(char *self) __asm__("FUN_08442040");
void g08442040(char *self)
{
    if (*(int *)(self + 24)) {
        char a[24];
        a08442040(a);
        b08442040(a + 4, self + 28);
        unsigned char b = self[44];
        d08442040(self, b, c08442040(self + 28), a, 1, 4);
        e08442040(a);
        f08442040(a);
    }
}


void a08556158(char *a) __asm__("FUN_0807dd08");
int b08556158(char *a, char *s) __asm__("FUN_0855613c");
Obj c08556158(char *p) __asm__("FUN_08368b20");
int d08556158(char *self, int b, const Obj &o, char *a, const int &x, const int &y) __asm__("FUN_08523a8c");
void e08556158(char *a) __asm__("FUN_0807a1cc");
void f08556158(char *a) __asm__("FUN_0807d524");

void g08556158(char *self) __asm__("FUN_08556158");
void g08556158(char *self)
{
    if (*(int *)(self + 24)) {
        char a[24];
        a08556158(a);
        b08556158(a + 4, self + 28);
        unsigned char b = self[44];
        d08556158(self, b, c08556158(self + 28), a, 1, 3);
        e08556158(a);
        f08556158(a);
    }
}

