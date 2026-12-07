/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */

extern char vA[] __asm__("d_0952e448");
extern char vB[] __asm__("d_0952e628");
extern char vC[] __asm__("d_0952e7f8");

struct Dv {
    char *m_vp;
    char m_4[16];
    char *m_cb;
    char m_pad[0x278 - 24];
    int *m_278;
};

void tf94ab4(int *) __asm__("FUN_08094ab4");
void del(int *) __asm__("FUN_0807e414");
void f77774(char *) __asm__("FUN_08077774");
void f4ac478(char *) __asm__("FUN_084ac478");
void f4d3c58(char *) __asm__("FUN_084d3c58");
void f753b4(Dv *) __asm__("FUN_080753b4");

void FUN_084a7144(Dv *a) __asm__("FUN_084a7144");
void FUN_084a7144(Dv *a)
{
    char *p = (char *)a + 20;
    a->m_vp = vA;
    a->m_cb = vB;
    char *q = (char *)a + 0x1d4;
    *(char **)q = vC;
    int *t = a->m_278;
    if (t) {
        tf94ab4(t);
        del(t);
    }
    f77774((char *)a + 0x274);
    f4ac478(q);
    f4d3c58(p);
    f753b4(a);
}
