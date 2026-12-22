/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListIaE7reserveEi=0x0837d6bc */
#include "CHBList.h"

class CValueStream {
public:
    CValueStream &operator>>(int &v) __asm__("FUN_08062310");
    CValueStream &operator<<(const int &v) __asm__("FUN_0806232e");
};

CValueStream &operator>>(CValueStream &s, signed char &v) __asm__("FUN_080ee4b4");
CValueStream &operator<<(CValueStream &s, const signed char &v) __asm__("FUN_080ee4d2");
CValueStream &writeBytes(const CHBList<signed char> &list, CValueStream &s) __asm__("FUN_084451e0");
CValueStream &readBytes(CHBList<signed char> &list, CValueStream &s) __asm__("FUN_084454b8");

template <> void CHBList<signed char>::reserve(int n);

CValueStream &writeBytes(const CHBList<signed char> &list, CValueStream &s)
{
    int n = list.m_count;
    s << n << list.m_default;
    for (int i = 0; i < list.m_count; i++)
        s << list.m_data[i];
    return s;
}

CValueStream &readBytes(CHBList<signed char> &list, CValueStream &s)
{
    int n = 0;
    s >> n >> list.m_default;
    list.reserve(n);
    for (int i = 0; i < n; i++)
        s >> list.m_data[i];
    list.m_count = n;
    return s;
}
