/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */

#include "CHBString.h"

void extMed7PutEmpty(void *dst, const int &a) __asm__("FUN_08f6f410");
void extMed7PutString(void *dst, const int &a, const CHBString &s) __asm__("FUN_08f6f500");

class ExtMed7Store {
public:
    void set(const int &a, const CHBString &s) __asm__("FUN_083accf0");

private:
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
};

void ExtMed7Store::set(const int &a, const CHBString &s)
{
    int empty = 0;
    {
        CHBString none((const char *)0);
        if (s == none || *(const char *const *)&s == hbEmptyString || *(const int *)(*(const char *const *)&s + 12) == 0)
            empty = 1;
    }
    if (empty)
        extMed7PutEmpty(&m_16, a);
    else
        extMed7PutString(&m_16, a, s);
    m_4 = 1;
}
