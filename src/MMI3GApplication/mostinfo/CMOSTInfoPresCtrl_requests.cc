/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CByteListC1Ev=0x08085636 _ZN9CByteListC1Ei=0x081b5dbc _ZN9CByteListD1Ev=0x0808588c _ZN11CFBlockListC1Ev=0x0806244c _ZN11CFBlockListD1Ev=0x080624a4 _ZN9CRegistryC1ERKS_=0x08063318 _ZN9CRegistryD1Ev=0x0806318c */
#include "CMOSTInfoPresCtrl.h"

extern const CHBTraceInfo traceRequestDeviceInfo __asm__("d_09d01acc");
extern const char textWrongDescription[] __asm__("s_096a6318");
extern const char textUnhandledDescription[] __asm__("s_096a6330");

void CMOSTInfoPresCtrl::requestDeviceInfo(const unsigned char &instance, const int &description)
{
    CHBTrace trace(&traceRequestDeviceInfo);
    if (instance == 0) {
        switch (description) {
        case DEVICE_NAME:
            m_persistence->readData(3, 0x110010);
            break;
        case DEVICE_IDENT: {
            unsigned short version = 0x1a36;
            CByteList data(4);
            data.append(version >> 8);
            data.append(version);
            data.append(version >> 8);
            data.append(version);
            responseDeviceInfo(2, ownDevice, instance, DEVICE_IDENT, data);
            break;
        }
        case DEVICE_VERSION:
            m_persistence->readString(1, 0x5002e);
            m_persistence->readString(1, 0x1006);
            m_persistence->readString(3, 0x11000c);
            m_persistence->readData(3, 0x110011);
            break;
        case DEVICE_SERIAL:
            m_persistence->readData(3, 32);
            break;
        default:
            trace.warning(textWrongDescription, description);
            break;
        }
    } else if (m_netBlock) {
        int id;
        switch (description) {
        case DEVICE_NAME:
            id = DEVICE_NAME;
            break;
        case DEVICE_IDENT:
            id = DEVICE_IDENT;
            break;
        case DEVICE_VERSION:
            id = DEVICE_VERSION;
            break;
        case DEVICE_SERIAL:
            id = DEVICE_SERIAL;
            break;
        default:
            trace.warning(textUnhandledDescription, description);
            return;
        }
        CMOSTInfoPresCtrl *self = this;
        CNetBlockClient *client = self;
        m_netBlock->requestDeviceInfo(client, (unsigned char)instance, id);
    }
}
