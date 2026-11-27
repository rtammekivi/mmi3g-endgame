/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _Z10hbListCopyI9CHBStringEvPT_PKS1_i=0x08064b88 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBList.h"

extern const char sourceFileDeviceRegistry[] __asm__("s_093d392c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileDeviceRegistry);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CHBString>(CHBString *dst, const CHBString *src, int n);

template <> CHBList<CHBString>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CHBString[m_capacity])), m_default()
{
}

template CHBList<CHBString>::CHBList(const CHBList<CHBString> &other);
template const CHBString &CHBList<CHBString>::operator[](int i) const;
template CHBList<CHBString>::~CHBList();
