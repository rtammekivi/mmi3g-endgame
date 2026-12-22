/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringD1Ev=0x08077774 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiMmeReadBuffer __asm__("d_09d045e8");
extern const char sReadBuffer[] __asm__("s_096d64f4");
extern const char sDriveInfo[] __asm__("s_096d6530");
extern const char sValid[] __asm__("s_096d6544");
extern const char sDriveId[] __asm__("s_096d654c");
extern const char sDriveType[] __asm__("s_096d6558");
extern const char sSlots[] __asm__("s_096d6564");
extern const char sProductId[] __asm__("s_096d6574");
extern const char sFirmware[] __asm__("s_096d6580");
extern const char sSerialNumber[] __asm__("s_096d658c");
extern const char sDate[] __asm__("s_096d659c");
extern const char sTime[] __asm__("s_096d65a4");
extern const char sVersion[] __asm__("s_096d65ac");
extern const char sVendorId[] __asm__("s_096d65bc");
extern const char sNoInfo[] __asm__("s_096d65c8");
extern const char sAvailable[] __asm__("s_096d65d0");
extern const char sInvalidKey[] __asm__("s_096d65dc");

void CEngineeringAccessMme::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&tiMmeReadBuffer);
    trace.info(sReadBuffer, key);
    CPersistenceData data;
    m_value = 0;
    int result = 0;
    switch (key) {
    case 0x100023:
        trace.info(sDriveInfo);
        if (m_driveManager->isInfoValid()) {
            trace.info(sValid);
            CDriveManager *manager = m_driveManager;
            const SDriveInfo &info = manager->info();
            m_value = manager->status().m_info;
            data.appendText(sDriveId);
            data.appendString(info.m_id);
            data.appendText(sDriveType);
            data.appendString(driveTypeText(info.m_type));
            data.appendText(sSlots);
            data.appendInteger(info.m_slots);
            data.appendText(sProductId);
            data.appendString(info.m_product);
            data.appendText(sFirmware);
            data.appendString(info.m_firmware);
            data.appendText(sSerialNumber);
            data.appendString(info.m_serial);
            data.appendText(sDate);
            data.appendString(info.m_date);
            data.appendText(sTime);
            data.appendString(info.m_time);
            data.appendText(sVersion);
            data.appendString(info.m_version);
            data.appendText(sVendorId);
            data.appendString(info.m_vendor);
        } else {
            data.appendText(sNoInfo);
            data.appendText(sAvailable);
        }
        data.terminate();
        break;
    default:
        trace.info(sInvalidKey);
        result = 2;
        break;
    }
    m_stub->responseReadBuffer(1, key, data, result);
}
