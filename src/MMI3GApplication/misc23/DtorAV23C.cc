/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);
struct O {
    virtual ~O();
};

extern int vt0[] __asm__("d_0959e4fc");
extern int vt1[] __asm__("d_0959e5b8");
extern int vt2[] __asm__("d_0959e5f4");
extern int gslot __asm__("d_09a383cc");
void rel(char *) __asm__("FUN_089eb7e8");
void d1(char *) __asm__("FUN_0804d4b0");
void d2(char *) __asm__("FUN_080847ec");
void d3(char *) __asm__("FUN_08077774");
void d4(char *) __asm__("FUN_080753b4");
void d5(char *) __asm__("FUN_09083bd0");
void f086018d0(char *self) __asm__("FUN_086018d0");

void f086018d0(char *self)
{
    *(int *)self = (int)vt0;
    int k = 61;
    ((int *)self)[k] = (int)vt1;
    k++;
    ((int *)self)[k] = (int)vt2;
    char *q = self + 0xfc;
    if (*(char **)(q + 20)) {
        rel(*(char **)(q + 20));
        delete *(O **)(q + 20);
        *(O **)(q + 20) = 0;
    }
    gslot = 0;
    d1(self + 0x128);
    d2(self + 0x118);
    d3(self + 0x114);
    d4(self + 0xf8);
    d5(self);
}
