/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavRouteRequestData.h"

CHBInputStream &operator>>(CHBInputStream &stream, CProxyHandle &value) __asm__("FUN_081cd514");
CHBInputStream &operator>>(CHBInputStream &stream, CNavTripRoute &value) __asm__("FUN_08e3255c");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_0805ed94");
CHBInputStream &operator>>(CHBInputStream &stream, CNavSelectionCriteria &value) __asm__("FUN_08e3b0d4");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_0805e99c");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned char &value) __asm__("FUN_0805e960");
CHBInputStream &operator>>(CHBInputStream &stream, CNavValue8e3df6c &value) __asm__("FUN_08e3e454");
CHBInputStream &operator>>(CHBInputStream &stream, CNavLocation &value) __asm__("FUN_081b06c8");
CHBInputStream &operator>>(CHBInputStream &stream, long &value) __asm__("FUN_08062310");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_0805e9d8");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &value) __asm__("FUN_0807809c");
CHBInputStream &operator>>(CHBInputStream &stream, CNavValue8e3ce54 &value) __asm__("FUN_08e3d14c");
CHBInputStream &operator>>(CHBInputStream &stream, CHBByteBuffer &value) __asm__("FUN_0807daf4");
CHBInputStream &operator>>(CHBInputStream &stream, CNavValue81d5110 &value) __asm__("FUN_081d5110");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CProxyHandle &value) __asm__("FUN_081cd532");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavTripRoute &value) __asm__("FUN_08e31e68");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_0805edb2");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavSelectionCriteria &value) __asm__("FUN_08e3a5b4");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavValue8e3df6c &value) __asm__("FUN_08e3e3e0");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavLocation &value) __asm__("FUN_081b0660");
CHBOutputStream &operator<<(CHBOutputStream &stream, const long &value) __asm__("FUN_0806232e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_0805e9f6");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBString &value) __asm__("FUN_08077954");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavValue8e3ce54 &value) __asm__("FUN_08e3d0d8");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBByteBuffer &value) __asm__("FUN_0807d92c");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavValue81d5110 &value) __asm__("FUN_081d512e");

CHBInputStream &operator>>(CHBInputStream &stream, CSNCNavRouteRequestData &data)
{
    stream >> data.m_0;
    stream >> data.m_12;
    stream >> data.m_2212;
    stream >> data.m_2216;
    stream >> data.m_2272;
    stream >> data.m_2274;
    stream >> data.m_2276;
    stream >> data.m_2300;
    stream >> data.m_2302;
    data.m_2304.read(stream);
    stream >> data.m_2320;
    stream >> data.m_2340;
    stream >> data.m_2344;
    stream >> data.m_2364;
    stream >> data.m_2368;
    stream >> data.m_2369;
    stream >> data.m_2370;
    stream >> data.m_2371;
    stream >> data.m_2372;
    stream >> data.m_2376;
    stream >> data.m_2378;
    stream >> data.m_2379;
    stream >> data.m_2380;
    stream >> data.m_2384;
    data.m_2388.read(stream);
    stream >> data.m_2404;
    stream >> data.m_2616;
    stream >> data.m_2640;
    stream >> data.m_2660;
    return stream;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CSNCNavRouteRequestData &data)
{
    stream << data.m_0;
    stream << data.m_12;
    stream << data.m_2212;
    stream << data.m_2216;
    stream << data.m_2272;
    stream << data.m_2274;
    stream << data.m_2276;
    stream << data.m_2300;
    stream << data.m_2302;
    data.m_2304.write(stream);
    stream << data.m_2320;
    stream << data.m_2340;
    stream << data.m_2344;
    stream << data.m_2364;
    stream << data.m_2368;
    stream << data.m_2369;
    stream << data.m_2370;
    stream << data.m_2371;
    stream << data.m_2372;
    stream << data.m_2376;
    stream << data.m_2378;
    stream << data.m_2379;
    stream << data.m_2380;
    stream << data.m_2384;
    data.m_2388.write(stream);
    stream << data.m_2404;
    stream << data.m_2616;
    stream << data.m_2640;
    stream << data.m_2660;
    return stream;
}
