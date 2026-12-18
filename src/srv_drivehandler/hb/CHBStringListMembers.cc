/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZN9CHBStringC1ERKS_=0x08050474 _ZN7CHBListI9CHBStringEC1Ei=0x08047d3c _ZNK7CHBListI9CHBStringEixEi=0x0804b664 _Z10hbListCopyI9CHBStringEvPT_PKS1_i=0x08047e30 _ZN7CHBListI9CHBStringED1Ev=0x08047d9c _ZdaPv=0x08055104 _ZN9CHBStringD1Ev=0x0804fd4c _ZN7CHBListI9CHBStringE6insertEiiPKS0_=0x08048098 _ZN7CHBListI9CHBStringE7reserveEi=0x08047ea8 _ZN7CHBListI9CHBStringE7squeezeEv=0x08051e38 */
#include "CHBString.h"
#include "CHBList.h"

extern const char sourceFileDeviceRegistry[] __asm__("s_08075f84");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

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
template void CHBList<CHBString>::insert(int index, int n, const CHBString *values);
template void CHBList<CHBString>::reserve(int n);
template void CHBList<CHBString>::squeeze();
