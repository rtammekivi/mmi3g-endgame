/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CTVHI01Types.h"

CValueStream &operator>>(CValueStream &s, int &v) __asm__("FUN_0805e9d8");
CValueStream &operator>>(CValueStream &s, unsigned &v) __asm__("FUN_0805ed94");
CValueStream &operator>>(CValueStream &s, unsigned char &v) __asm__("FUN_0805e960");
CValueStream &operator>>(CValueStream &s, CHBString &v) __asm__("FUN_0807809c");
CValueStream &operator>>(CValueStream &s, CTVFlags &v) __asm__("FUN_08473cd0");
CValueStream &operator>>(CValueStream &s, CTVServiceIds &v) __asm__("FUN_08473d00");
CValueStream &operator>>(CValueStream &s, CTVEpgEvent &v) __asm__("FUN_08473a98");
CValueStream &operator<<(CValueStream &s, const int &v) __asm__("FUN_0805e9f6");
CValueStream &operator<<(CValueStream &s, const unsigned char &v) __asm__("FUN_0805e97e");
CValueStream &operator<<(CValueStream &s, const CHBString &v) __asm__("FUN_08077954");
CValueStream &operator<<(CValueStream &s, const CTVSignal &v) __asm__("FUN_08473c3c");
CValueStream &operator<<(CValueStream &s, const CTVFlags &v) __asm__("FUN_08473df4");
CValueStream &operator<<(CValueStream &s, const CTVServiceIds &v) __asm__("FUN_08473e24");
CValueStream &operator<<(CValueStream &s, const CTVEpgEvent &v) __asm__("FUN_08473afc");
CValueStream &readStandard(CValueStream &s, int &v) __asm__("FUN_0847396c");
CValueStream &writeStandard(CValueStream &s, const int &v) __asm__("FUN_0847398a");
CValueStream &operator>>(CValueStream &s, CTVSignal &v) __asm__("FUN_08473be0");
CValueStream &operator>>(CValueStream &s, CTVStation &v) __asm__("FUN_08473d48");
CValueStream &operator<<(CValueStream &s, const CTVStation &v) __asm__("FUN_08473e6c");
int lockFromByte(const unsigned char &c) __asm__("FUN_08473b60");
int standardFromByte(const unsigned char &c) __asm__("FUN_08473b9a");
int stateFromByte(const unsigned char &c) __asm__("FUN_08473c84");

int lockFromByte(const unsigned char &c)
{
    int lock = 255;
    switch (c) {
    case 0:
        lock = 0;
        break;
    case 1:
        lock = 1;
        break;
    case 255:
        lock = 255;
        break;
    default:
        lock = 255;
        break;
    }
    return lock;
}

int standardFromByte(const unsigned char &c)
{
    int standard = 255;
    switch (c) {
    case 255:
        standard = 255;
        break;
    case 0:
        standard = 0;
        break;
    case 1:
        standard = 1;
        break;
    case 2:
        standard = 2;
        break;
    default:
        standard = 255;
        break;
    }
    return standard;
}

int stateFromByte(const unsigned char &c)
{
    int state = 0;
    switch (c) {
    case 0:
        state = 0;
        break;
    case 1:
        state = 1;
        break;
    case 2:
        state = 2;
        break;
    case 3:
        state = 3;
        break;
    case 4:
        state = 4;
        break;
    case 255:
        state = 255;
        break;
    default:
        state = 0;
        break;
    }
    return state;
}

CValueStream &operator>>(CValueStream &s, CTVSignal &v)
{
    s >> v.m_quality;
    unsigned char c = 0;
    s >> c;
    v.m_locked = lockFromByte(c);
    s >> c;
    v.m_standard = standardFromByte(c);
    return s;
}

CValueStream &operator>>(CValueStream &s, CTVStation &v)
{
    s >> v.m_index;
    s >> v.m_name;
    s >> v.m_ensemble;
    unsigned char c = 0;
    s >> c;
    v.m_state = stateFromByte(c);
    s >> v.m_preset;
    s >> v.m_signal;
    s >> v.m_flags;
    s >> v.m_ids;
    readStandard(s, v.m_standard);
    s >> v.m_event;
    return s;
}

CValueStream &operator<<(CValueStream &s, const CTVStation &v)
{
    s << v.m_index;
    s << v.m_name;
    s << v.m_ensemble;
    s << (unsigned char)v.m_state;
    s << v.m_preset;
    s << v.m_signal;
    s << v.m_flags;
    s << v.m_ids;
    writeStandard(s, v.m_standard);
    s << v.m_event;
    return s;
}
