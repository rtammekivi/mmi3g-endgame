/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI9CHBStringEvPT_PKS1_i=0x08064b88 _ZN7CHBListI9CHBStringE7reserveEi=0x0806c5c4 _ZN7CHBListI9CHBStringE7squeezeEv=0x0807b074 */
#include "CHBString.h"
#include "CHBList.h"

template <> void hbListCopy(CHBString *to, const CHBString *from, int n);
template void CHBList<CHBString>::reserve(int n);
template void CHBList<CHBString>::squeeze();

class CHBOutputStream;
CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_0806232e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBString &text) __asm__("FUN_08077954");
CHBOutputStream &write(const CHBList<CHBString> &list, CHBOutputStream &stream) __asm__("FUN_0806c720");

CHBOutputStream &write(const CHBList<CHBString> &list, CHBOutputStream &stream)
{
    stream << list.count() << list.m_default;
    for (int i = 0; i < list.m_count; i++)
        stream << list.m_data[i];
    return stream;
}
