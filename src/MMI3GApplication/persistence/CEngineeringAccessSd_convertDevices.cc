/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: */
#include "CEngineeringAccess.h"

extern const char sSecureDigital[] __asm__("s_096d0db0");
extern const char sMultimediaCard[] __asm__("s_096d0dc0");
extern const char sMiniSecureDigital[] __asm__("s_096d0dd0");
extern const char sTransflash[] __asm__("s_096d0de4");
extern const char sWlanCard[] __asm__("s_096d0e00");
extern const char sUnknownType[] __asm__("s_096d0e10");

void CEngineeringAccessSd::convertDevices(const CMlDeviceList &devices, CPersistenceData &data)
{
    for (int i = 0; i < devices.size(); i++) {
        data.appendString(devices.at(i).m_name);
        switch (devices.at(i).m_id) {
        case 441:
            data.appendText(sSecureDigital);
            break;
        case 442:
            data.appendText(sMultimediaCard);
            break;
        case 443:
            data.appendText(sMiniSecureDigital);
            break;
        case 444:
            data.appendText(sTransflash);
            break;
        case 445:
            data.appendText(sWlanCard);
            break;
        default:
            data.appendText(sUnknownType);
            break;
        }
    }
    data.terminate();
}
