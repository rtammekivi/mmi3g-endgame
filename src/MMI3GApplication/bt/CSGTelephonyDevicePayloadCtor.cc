/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN19CTelephonyEntryListC1Ev=0x084a85ac _ZN25CSGTelephonyDevicePayloadC1Ev=0x084daa94 */
#include "CHBString.h"

struct CTelephonyEntryList {
    CTelephonyEntryList();
    int m_0[6];
};

struct CSGTelephonyDevicePayload {
    CSGTelephonyDevicePayload();
    int m_0;
    CHBString m_4;
    int m_8[5];
    CTelephonyEntryList m_28;
    CHBString m_52;
    int m_56;
    CHBString m_60;
    int m_64[3];
    CHBString m_76;
    int m_80[2];
    CHBString m_88;
    CHBString m_92;
};

CSGTelephonyDevicePayload::CSGTelephonyDevicePayload()
{
}
