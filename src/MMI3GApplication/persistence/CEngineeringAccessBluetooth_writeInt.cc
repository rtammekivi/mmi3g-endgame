/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiBluetoothWriteInt __asm__("d_09d04648");
extern const char sWriteInt[] __asm__("s_096d6ab4");
extern const char sActive[] __asm__("s_096d6af4");
extern const char sStoredActive[] __asm__("s_096d6b1c");
extern const char sDeleteLinkKeys[] __asm__("s_096d6b44");
extern const char sDeleteExceptHandsets[] __asm__("s_096d6b6c");
extern const char sDeleteAll[] __asm__("s_096d6ba8");
extern const char sDeleteHeadsets[] __asm__("s_096d6bd4");
extern const char sActivateHandsfree[] __asm__("s_096d6bf4");
extern const char sConnectHandset[] __asm__("s_096d6c14");
extern const char sConnectHandsetActive[] __asm__("s_096d6c3c");
extern const char sUnknownKey[] __asm__("s_096d6c64");

void CEngineeringAccessBluetooth::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiBluetoothWriteInt);
    trace.info(sWriteInt, key);
    switch (key) {
    case 0xf0004: {
        trace.info(sActive, value);
        int mode;
        switch (value) {
        case 0:
            mode = 1;
            break;
        case 1:
            mode = 0;
            break;
        default:
            m_stub->responseWriteInt(1, key, 4);
            return;
        }
        m_client->setMode(this, mode);
        m_pending |= 1;
        break;
    }
    case 0xf0005: {
        trace.info(sStoredActive, value);
        int active;
        switch (value) {
        case 0:
            active = 0;
            break;
        case 1:
            active = 1;
            break;
        default:
            m_stub->responseWriteInt(1, key, 4);
            return;
        }
        m_settings->storeActive(this, active);
        m_pending |= 2;
        break;
    }
    case 0xf0006:
        trace.info(sDeleteLinkKeys, value);
        switch (value) {
        case 0:
            m_stub->responseWriteInt(1, key, 0);
            break;
        case 1:
            trace.info(sDeleteExceptHandsets);
            m_settings->deleteLinkKeys(1);
            m_stub->responseWriteInt(1, key, 0);
            break;
        case 2:
            trace.info(sDeleteAll);
            m_settings->deleteLinkKeys(0);
            m_stub->responseWriteInt(1, key, 0);
            break;
        case 3:
            trace.info(sDeleteHeadsets);
            m_settings->deleteLinkKeys(2);
            m_stub->responseWriteInt(1, key, 0);
            break;
        default:
            m_stub->responseWriteInt(1, key, 4);
            break;
        }
        break;
    case 0xf0022:
        trace.info(sActivateHandsfree);
        m_settings->activateHandsfree(this, value == 0);
        break;
    case 0xf0010:
        trace.info(sConnectHandset);
        if (value == 1) {
            trace.info(sConnectHandsetActive);
            CBluetoothSettingsListener *listener = 0;
            if (this)
                listener = this;
            m_settings->connectHandset(listener);
        }
        break;
    default:
        trace.info(sUnknownKey);
        m_stub->responseWriteInt(1, key, 2);
        break;
    }
}
