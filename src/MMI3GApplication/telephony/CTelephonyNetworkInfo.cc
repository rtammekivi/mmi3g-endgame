/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CTelephonyNetworkInfoC1ER12CValueStream=0x08472400 */
#include "CHBString.h"

class CValueStream;
class CTelephonyNetworkInfo;

CValueStream &operator>>(CValueStream &s, CTelephonyNetworkInfo &info) __asm__("FUN_08472280");

class CTelephonyNetworkInfo {
public:
    explicit CTelephonyNetworkInfo(CValueStream &s);

private:
    unsigned char m_type;
    CHBString m_name;
    int m_8;
    int m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    int m_40;
    CHBString m_44;
    unsigned short m_48;
    int m_52[5];
    CHBString m_72;
    int m_76[10];
    CHBString m_116;
};

CTelephonyNetworkInfo::CTelephonyNetworkInfo(CValueStream &s)
{
    s >> *this;
}
