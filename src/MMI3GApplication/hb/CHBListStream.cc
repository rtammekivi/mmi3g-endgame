/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListItE7reserveEi=0x08062744 */
#include "CHBList.h"

template <> void CHBList<unsigned short>::reserve(int n);

class CHBListStream {
public:
    CHBListStream &operator<<(const int &value) __asm__("FUN_0806232e");
    CHBListStream &operator<<(const unsigned short &value) __asm__("FUN_0805e9ba");
    CHBListStream &operator>>(int &value) __asm__("FUN_08062310");
    CHBListStream &operator>>(unsigned short &value) __asm__("FUN_0805e99c");
};

CHBListStream &write(const CHBList<unsigned short> &list, CHBListStream &stream) __asm__("FUN_080625e4");
CHBListStream &read(CHBList<unsigned short> &list, CHBListStream &stream) __asm__("FUN_080627b4");

CHBListStream &write(const CHBList<unsigned short> &list, CHBListStream &stream)
{
    stream << list.count() << list.m_default;
    for (int i = 0; i < list.m_count; i++)
        stream << list.m_data[i];
    return stream;
}

CHBListStream &read(CHBList<unsigned short> &list, CHBListStream &stream)
{
    int count = 0;
    stream >> count >> list.m_default;
    list.reserve(count);
    for (int i = 0; i < count; i++)
        stream >> list.m_data[i];
    list.m_count = count;
    return stream;
}
