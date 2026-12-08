/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Sub12D {
    char m_0[8];
    int m_8;
    void set(const int &v) { m_8 = v; }
};

struct Ctrl12D {
    int m_0;
    char m_4[60];
    Sub12D m_64;
    char m_76[4];
    void f085d72a8(int a) __asm__("FUN_085d72a8");
};

void pre085d72a8() __asm__("FUN_085d7080");
void post085d72a8(char *p) __asm__("FUN_085d7298");

void Ctrl12D::f085d72a8(int a)
{
    pre085d72a8();
    m_64.set(a);
    post085d72a8(m_76);
}
