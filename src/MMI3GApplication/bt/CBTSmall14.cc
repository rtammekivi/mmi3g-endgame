/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"

const char **getName() __asm__("FUN_0804d424");
void hbAssertWarn(int line, const char *file) __asm__("FUN_08084d14");
extern const char file96f1944[] __asm__("s_096f1944");
void send83a30(void *o, const int &v) __asm__("FUN_08983a30");

CHBString f08811ae0() __asm__("FUN_08811ae0");
CHBString f08811ae0()
{
    return CHBString(*getName());
}

class CSmsM {
public:
    void f08972ad4(int a) __asm__("FUN_08972ad4");
    void f08983a54(int a) __asm__("FUN_08983a54");

private:
    char m_pad[4];
    int m_4;
};

void CSmsM::f08972ad4(int a)
{
    if (m_4 && a != m_4) {
        hbAssertWarn(119, file96f1944);
        return;
    }
    m_4 = a;
}

void CSmsM::f08983a54(int a)
{
    int n = 0;
    if (a == 516 || a == 517)
        n = 5;
    send83a30(this, n);
}

struct IntList089889e8 {
    int m_count;
    int m_cap;
    int *m_data;
    int lastIndexOf(const int &v) const __asm__("FUN_089889e8");
};

int IntList089889e8::lastIndexOf(const int &v) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            i--;
        } while (i != -1 && v != m_data[i]);
    }
    return i;
}
