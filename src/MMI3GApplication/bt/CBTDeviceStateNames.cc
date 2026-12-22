/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
const char *btServiceClassName(int id) __asm__("FUN_08f6d1b0");

extern const char sourceFile[] __asm__("s_09931190");
extern const char csNotConnected[] __asm__("s_09931250");
extern const char csConnected[] __asm__("s_09931260");
extern const char csConnectionLost[] __asm__("s_09931270");
extern const char csConnectionAborted[] __asm__("s_09931284");
extern const char invalidConnectionStatus[] __asm__("s_0993129c");
extern const char unhandledConnectionStatus[] __asm__("s_099312b8");
extern const char dsUnknown[] __asm__("s_099312e0");
extern const char dsPairedAndTrusted[] __asm__("s_099312ec");
extern const char dsPairedAndUntrusted[] __asm__("s_09931300");
extern const char unknownName[] __asm__("s_09931318");
extern const char dcNotInRange[] __asm__("s_09931328");
extern const char dcInRangeNotConnected[] __asm__("s_09931338");
extern const char dcInRangePhysicalLink[] __asm__("s_09931350");
extern const char dcInRangeServiceConnected[] __asm__("s_09931368");

enum CBTConnectionStatus {
    CS_NotConnected,
    CS_Connected,
    CS_ConnectionLost,
    CS_ConnectionAborted,
};

enum CBTDeviceStatus {
    DS_Unknown,
    DS_PairedAndTrusted,
    DS_PairedAndUntrusted,
};

enum CBTDeviceConnection {
    DC_NotInRange,
    DC_InRangeNotConnected,
    DC_InRangePhysicalLink,
    DC_InRangeServiceConnected,
};

class CBTServiceClass {
public:
    CBTServiceClass();
    bool operator==(const CBTServiceClass &other) const __asm__("FUN_08f6d26c");
    CHBString connectionStatusName() const __asm__("FUN_08f6d2a0");
    CHBString name() const __asm__("FUN_08f6d338");

private:
    CBTConnectionStatus m_status;
    int m_id;
    unsigned char m_available;
};

CHBString btDeviceStatusName(CBTDeviceStatus status) __asm__("FUN_08f6d444");
CHBString btDeviceConnectionName(CBTDeviceConnection connection) __asm__("FUN_08f6d4c0");

bool CBTServiceClass::operator==(const CBTServiceClass &other) const
{
    bool same = true;
    if (m_status != other.m_status || m_id != other.m_id || m_available != other.m_available)
        same = false;
    return same;
}

CHBString CBTServiceClass::connectionStatusName() const
{
    CHBString name;
    switch (m_status) {
    case CS_NotConnected:
        name = csNotConnected;
        break;
    case CS_Connected:
        name = csConnected;
        break;
    case CS_ConnectionLost:
        name = csConnectionLost;
        break;
    case CS_ConnectionAborted:
        name = csConnectionAborted;
        break;
    default:
        name = invalidConnectionStatus;
        hbFatal(110, sourceFile, unhandledConnectionStatus);
        break;
    }
    return name;
}

CHBString CBTServiceClass::name() const
{
    return CHBString(btServiceClassName(m_id));
}

CHBString btDeviceStatusName(CBTDeviceStatus status)
{
    CHBString name;
    switch (status) {
    case DS_Unknown:
        name = dsUnknown;
        break;
    case DS_PairedAndTrusted:
        name = dsPairedAndTrusted;
        break;
    case DS_PairedAndUntrusted:
        name = dsPairedAndUntrusted;
        break;
    default:
        name = unknownName;
        break;
    }
    return name;
}

CHBString btDeviceConnectionName(CBTDeviceConnection connection)
{
    CHBString name;
    switch (connection) {
    case DC_NotInRange:
        name = dcNotInRange;
        break;
    case DC_InRangeNotConnected:
        name = dcInRangeNotConnected;
        break;
    case DC_InRangePhysicalLink:
        name = dcInRangePhysicalLink;
        break;
    case DC_InRangeServiceConnected:
        name = dcInRangeServiceConnected;
        break;
    default:
        name = unknownName;
        break;
    }
    return name;
}
