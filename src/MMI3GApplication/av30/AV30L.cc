/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN3ObjD1Ev=0x08084da2 */

struct Obj {
    ~Obj();
    int m_[2];
};

void a0842dd5c(char *a) __asm__("FUN_0807dd08");
Obj c0842dd5c(char *p) __asm__("FUN_08368b20");
int d0842dd5c(char *self, int b, const Obj &o, char *a, const int &x, const int &y) __asm__("FUN_08523b5c");
void e0842dd5c(char *a) __asm__("FUN_0807a1cc");
void f0842dd5c(char *a) __asm__("FUN_0807d524");
int p0_0842dd5c(char *a, char *s) __asm__("FUN_0842dd40");
int p1_0842dd5c(char *a, char *s) __asm__("FUN_0842dd04");
int p2_0842dd5c(char *a, char *s) __asm__("FUN_0842dcc8");
int p3_0842dd5c(char *a, char *s) __asm__("FUN_0842dc8c");
int p4_0842dd5c(char *a, char *s) __asm__("FUN_0842dc50");
int p5_0842dd5c(char *a, char *s) __asm__("FUN_0842dc14");
int p6_0842dd5c(char *a, char *s) __asm__("FUN_0842dbd8");

void g0842dd5c(char *self) __asm__("FUN_0842dd5c");
void g0842dd5c(char *self)
{
    if (*(int *)(self + 24)) {
        char a[24];
        a0842dd5c(a);
        p0_0842dd5c(a + 4, self + 28);
        d0842dd5c(self, (unsigned char)self[44], c0842dd5c(self + 28), a, 0, 3);
        e0842dd5c(a);
        p1_0842dd5c(a + 4, self + 92);
        d0842dd5c(self, (unsigned char)self[108], c0842dd5c(self + 92), a, 0, 3);
        e0842dd5c(a);
        {
            char *m = self + 156;
            p2_0842dd5c(a + 4, m);
            d0842dd5c(self, (unsigned char)m[16], c0842dd5c(m), a, 0, 3);
            e0842dd5c(a);
        }
        {
            char *m = self + 220;
            p3_0842dd5c(a + 4, m);
            d0842dd5c(self, (unsigned char)m[16], c0842dd5c(m), a, 0, 3);
            e0842dd5c(a);
        }
        {
            char *m = self + 284;
            p4_0842dd5c(a + 4, m);
            d0842dd5c(self, (unsigned char)m[16], c0842dd5c(m), a, 0, 3);
            e0842dd5c(a);
        }
        {
            char *m = self + 348;
            p5_0842dd5c(a + 4, m);
            d0842dd5c(self, (unsigned char)m[16], c0842dd5c(m), a, 0, 3);
            e0842dd5c(a);
        }
        {
            char *m = self + 412;
            p6_0842dd5c(a + 4, m);
            d0842dd5c(self, (unsigned char)m[16], c0842dd5c(m), a, 0, 3);
            e0842dd5c(a);
        }
        f0842dd5c(a);
    }
}
