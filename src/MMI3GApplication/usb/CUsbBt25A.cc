/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern char vt089c7278[] __asm__("d_0971d150");
void a089c7278(int s, void *p) __asm__("FUN_08c6f068");
void b089c7278(void *p) __asm__("FUN_080b43a4");
void c089c7278(void *p) __asm__("FUN_08fb560c");
void d089c7278(void *p) __asm__("FUN_080753b4");
void del089c7278(void *p) __asm__("FUN_0807e414");

struct U25 {
    void d1() __asm__("FUN_089c7278");
    char *vt;
    char m_4[16];
    char *m_14;
    char m_18[0xb4 - 0x18];
    char *m_b4;
    char m_b8[0xc4 - 0xb8];
    int m_c4;
};

void U25::d1()
{
    vt = vt089c7278;
    m_14 = vt089c7278 + 32;
    char *s = (char *)this;
    s += 0xb4;
    *(char **)s = vt089c7278 + 96;
    a089c7278(m_c4, s);
    b089c7278(s);
    c089c7278((char *)this + 20);
    d089c7278(this);
}
