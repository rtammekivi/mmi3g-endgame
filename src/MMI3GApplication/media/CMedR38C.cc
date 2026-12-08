/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10T087cb9e0aC1Ei=0x08328d14 _ZN10T087cb9e0aD1Ev=0x08305d40 _ZN10T087cb9e0bD1Ev=0x08327d48 _ZN10T087cb9e0cC1Eii=0x08f5b114 _ZN10T087cb9e0cD1Ev=0x08f5afa4 */
#include "CHBString.h"

struct T087cb9e0a {
    T087cb9e0a(int v);
    ~T087cb9e0a();
    int m_0;
    int m_4;
};
struct T087cb9e0b {
    ~T087cb9e0b();
    int m_0;
    int m_4;
};
struct T087cb9e0c {
    T087cb9e0c(int a, int b);
    ~T087cb9e0c();
    void add(const CHBString &s, const T087cb9e0a &v) __asm__("FUN_08f5b088");
    T087cb9e0b get() __asm__("FUN_08f5af2c");
    int m_[4];
};
extern const char vt087cb9e0[] __asm__("d_096247f8");
void base087cb9e0(char *p) __asm__("FUN_08f5b354");
void m087cb9e0a(char *p) __asm__("FUN_087cb488");
int m087cb9e0b(char *p, const CHBString &s, const T087cb9e0b &v) __asm__("FUN_087cb9a4");
extern const char s087cb9e0_0[] __asm__("s_0962481c");
extern const char s087cb9e0_1[] __asm__("s_09624830");
extern const char s087cb9e0_2[] __asm__("s_0962483c");
extern const char s087cb9e0_3[] __asm__("s_09624850");
extern const char s087cb9e0_4[] __asm__("s_0962485c");
extern const char s087cb9e0_5[] __asm__("s_09624868");
extern const char s087cb9e0_6[] __asm__("s_0962487c");
void f087cb9e0(char *self) __asm__("FUN_087cb9e0");

void f087cb9e0(char *self)
{
    base087cb9e0(self);
    *(const char **)self = vt087cb9e0;
    m087cb9e0a(self + 4);
    T087cb9e0c st(3, 1);
    {
        CHBString s(s087cb9e0_0);
        T087cb9e0a v(0x177000);
        st.add(s, v);
    }
    {
        CHBString s(s087cb9e0_1);
        T087cb9e0a v(1);
        st.add(s, v);
    }
    {
        CHBString s(s087cb9e0_2);
        T087cb9e0a v(3);
        st.add(s, v);
    }
    {
        CHBString s(s087cb9e0_3);
        T087cb9e0a v(0x400);
        st.add(s, v);
    }
    {
        CHBString s(s087cb9e0_4);
        T087cb9e0a v(0x100);
        st.add(s, v);
    }
    {
        CHBString s(s087cb9e0_5);
        T087cb9e0a v(0);
        st.add(s, v);
    }
    CHBString s(s087cb9e0_6);
    T087cb9e0b v = st.get();
    m087cb9e0b(self + 4, s, v);
}
