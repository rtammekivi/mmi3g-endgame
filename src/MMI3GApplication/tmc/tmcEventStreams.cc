/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "tmcEvents.h"

class CHBMessageStream {
public:
    CHBMessageStream &operator<<(const int &value) __asm__("FUN_0806232e");
    CHBMessageStream &operator>>(int &value) __asm__("FUN_08062310");
    CHBMessageStream &operator<<(const CTmcEventData &event) __asm__("FUN_080f61f4");
    CHBMessageStream &operator>>(CTmcEventData &event) __asm__("FUN_080f5f9c");
};

class CTmcEventDataList {
public:
    void reserve(int count) __asm__("FUN_080f12b8");
    int write(CHBMessageStream &stream) const;

    int m_count;
    int m_capacity;
    CTmcEventData *m_data;
    CTmcEventData m_default;
};

CHBMessageStream &operator<<(const CTmcEventDataList &list, CHBMessageStream &stream) __asm__("FUN_080f1188");
CHBMessageStream &operator>>(CTmcEventDataList &list, CHBMessageStream &stream) __asm__("FUN_080f1384");

CHBMessageStream &operator<<(const CTmcEventDataList &list, CHBMessageStream &stream)
{
    int count = list.m_count;
    stream << count << list.m_default;
    for (int i = 0; i < list.m_count; i++)
        stream << list.m_data[i];
    return stream;
}

CHBMessageStream &operator>>(CTmcEventDataList &list, CHBMessageStream &stream)
{
    int count = 0;
    stream >> count >> list.m_default;
    list.reserve(count);
    for (int i = 0; i < count; i++)
        stream >> list.m_data[i];
    list.m_count = count;
    return stream;
}
