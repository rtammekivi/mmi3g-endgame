/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern int vt[] __asm__("d_09719150");
extern int vt2[] __asm__("d_097191d4");
extern int vt3[] __asm__("d_097191e8");
void a1(int, int) __asm__("FUN_08c6f068");
void a2(int, int) __asm__("FUN_08390884");
void a3(int) __asm__("FUN_083907fc");
void a4(char *) __asm__("FUN_08523fc4");
void a5(char *) __asm__("FUN_089b96f8");
void a6(char *) __asm__("FUN_08077774");
void a7(char *) __asm__("FUN_089b7860");
void a8(char *) __asm__("FUN_08391aa4");
void a9(char *) __asm__("FUN_080b43a4");
void a10(char *) __asm__("FUN_091c6120");
void a11(char *) __asm__("FUN_080753b4");
void del(void *) __asm__("FUN_0807e414");
void f089b8b84(char *self) __asm__("FUN_089b8b84");

void f089b8b84(char *self)
{
    *(int *)self = (int)vt;
    *(int *)(self + 20) = (int)vt + 52;
    char *p = self + 0x90;
    *(int *)p = (int)vt + 112;
    char *q = self + 0xa0;
    *(int *)q = (int)vt2;
    char *r = self + 0xb0;
    *(int *)r = (int)vt3;
    char *s = self + 0xbc;
    a1(*(int *)(s + 4), (int)p);
    a2(*(int *)s, (int)q);
    a3(*(int *)s);
    a4(self + 0x118);
    a5(self + 0xe0);
    a6(self + 0xb4);
    a7(r);
    a8(q);
    a9(p);
    a10(self + 20);
    a11(self);
    del(self);
}
