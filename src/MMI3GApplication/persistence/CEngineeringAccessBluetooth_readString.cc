/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17SBluetoothPassKeyC1ERKS_=0x09132f20 _ZN17SBluetoothPassKeyD1Ev=0x09132f44 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiBluetoothReadString __asm__("d_09d04624");
extern const char sReadString[] __asm__("s_096d6dbc");
extern const char sInvalidKeyText[] __asm__("s_096d6e00");
extern const char sPassKey[] __asm__("s_096d6e0c");
extern const char sNotAvailable[] __asm__("s_096d6e1c");
extern const char sDefaultPassKey[] __asm__("s_096d6e84");
extern const char sUnknownKey[] __asm__("s_096d6e90");

void CEngineeringAccessBluetooth::requestReadString(const long long &key)
{
    CHBTrace trace(&tiBluetoothReadString);
    trace.info(sReadString, key);
    CHBString text(sInvalidKeyText);
    switch (key) {
    case 0xf0008: {
        trace.info(sPassKey);
        CBluetoothClient *client = m_client;
        m_value = client->m_passKeyStatus;
        SBluetoothPassKey passKey(client->passKey());
        if (m_value == 2) {
            text = passKey.m_passKey;
            if (text.size() > 3)
                text = text.left(4);
            m_stub->responseReadString(1, key, text, 0);
        } else {
            trace.info(sNotAvailable);
            text.format(sDefaultPassKey, 1234);
            m_stub->responseReadString(1, key, text, 4);
        }
        break;
    }
    default:
        trace.info(sUnknownKey);
        m_stub->responseReadString(1, key, text, 2);
        break;
    }
}
