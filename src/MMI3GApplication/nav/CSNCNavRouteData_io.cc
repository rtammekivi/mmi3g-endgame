/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavRouteData.h"

CHBInputStream &operator>>(CHBInputStream &stream, CNavValue81d2a6c &value) __asm__("FUN_081d2cb0");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned char &value) __asm__("FUN_0805e960");
CHBInputStream &operator>>(CHBInputStream &stream, CNavValue81d2bc8 &value) __asm__("FUN_081d2e28");
CHBInputStream &operator>>(CHBInputStream &stream, CProxyHandle &value) __asm__("FUN_081cd514");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_0805e99c");
CHBInputStream &operator>>(CHBInputStream &stream, CNavTripRoute &value) __asm__("FUN_08e3255c");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_0805ed94");
CHBInputStream &operator>>(CHBInputStream &stream, CNavSelectionCriteria &value) __asm__("FUN_08e3b0d4");
CHBInputStream &operator>>(CHBInputStream &stream, CHBByteBuffer &value) __asm__("FUN_0807daf4");
CHBInputStream &operator>>(CHBInputStream &stream, CNavValue81d2b1c &value) __asm__("FUN_081d2d30");
CHBInputStream &operator>>(CHBInputStream &stream, long &value) __asm__("FUN_08062310");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_0805e9d8");
CHBInputStream &operator>>(CHBInputStream &stream, CNavValue8e34890 &value) __asm__("FUN_08e34a0c");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &value) __asm__("FUN_0807809c");
CHBInputStream &operator>>(CHBInputStream &stream, CNavLocation &value) __asm__("FUN_081b06c8");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavValue81d2a6c &value) __asm__("FUN_081d2c64");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavValue81d2bc8 &value) __asm__("FUN_081d2dd4");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CProxyHandle &value) __asm__("FUN_081cd532");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavTripRoute &value) __asm__("FUN_08e31e68");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_0805edb2");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavSelectionCriteria &value) __asm__("FUN_08e3a5b4");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBByteBuffer &value) __asm__("FUN_0807d92c");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavValue81d2b1c &value) __asm__("FUN_081d2cfc");
CHBOutputStream &operator<<(CHBOutputStream &stream, const long &value) __asm__("FUN_0806232e");
CHBOutputStream &operator<<(CHBOutputStream &stream, const int &value) __asm__("FUN_0805e9f6");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavValue8e34890 &value) __asm__("FUN_08e34738");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBString &value) __asm__("FUN_08077954");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CNavLocation &value) __asm__("FUN_081b0660");

CHBInputStream &operator>>(CHBInputStream &stream, CSNCNavRouteData &data)
{
    stream >> data.m_0;
    stream >> data.m_16;
    stream >> data.m_20;
    stream >> data.m_52;
    stream >> data.m_64;
    stream >> data.m_68;
    stream >> data.m_2268;
    stream >> data.m_2272;
    stream >> data.m_2328;
    stream >> data.m_2332;
    stream >> data.m_2356;
    stream >> data.m_2380;
    stream >> data.m_2384;
    stream >> data.m_2388;
    stream >> data.m_2392;
    stream >> data.m_2412;
    stream >> data.m_2416;
    stream >> data.m_2420;
    stream >> data.m_2424;
    stream >> data.m_2425;
    stream >> data.m_2428;
    stream >> data.m_2432;
    stream >> data.m_2436;
    stream >> data.m_2460;
    stream >> data.m_2464;
    stream >> data.m_2468;
    stream >> data.m_2472;
    stream >> data.m_2496;
    return stream;
}

CHBOutputStream &operator<<(CHBOutputStream &stream, const CSNCNavRouteData &data)
{
    stream << data.m_0;
    stream << data.m_16;
    stream << data.m_20;
    stream << data.m_52;
    stream << data.m_64;
    stream << data.m_68;
    stream << data.m_2268;
    stream << data.m_2272;
    stream << data.m_2328;
    stream << data.m_2332;
    stream << data.m_2356;
    stream << data.m_2380;
    stream << data.m_2384;
    stream << data.m_2388;
    stream << data.m_2392;
    stream << data.m_2412;
    stream << data.m_2416;
    stream << data.m_2420;
    stream << data.m_2424;
    stream << data.m_2425;
    stream << data.m_2428;
    stream << data.m_2432;
    stream << data.m_2436;
    stream << data.m_2460;
    stream << data.m_2464;
    stream << data.m_2468;
    stream << data.m_2472;
    stream << data.m_2496;
    return stream;
}
