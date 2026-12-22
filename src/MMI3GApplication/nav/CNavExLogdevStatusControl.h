#ifndef CNAVEXLOGDEVSTATUSCONTROL_H
#define CNAVEXLOGDEVSTATUSCONTROL_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevStatusControlClient {
public:
    CNavExLogdevStatusControlClient();
    virtual ~CNavExLogdevStatusControlClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevStatusControl {
public:
    CNavExLogdevStatusControl(int instance);
    virtual ~CNavExLogdevStatusControl();
    void setNav_UserInterfaceLanguage(const CNavLanguage &language) __asm__("FUN_08e294f4");
    void setNav_DatabaseLanguage(const CNavLanguage &language) __asm__("FUN_08e295c4");
    void setNav_DateTime(const CNavDateTime &dateTime) __asm__("FUN_08e298f4");
    void setNav_VersionInfo(const CNavVersionSet &versions) __asm__("FUN_08e29b4c");
    void requestNav_PreloadDatabase(const CNavWritable &criteria, int mode) __asm__("FUN_08e29a90");
    unsigned short requestNav_DiagnosisStart(unsigned short &session, const CHBString &command) __asm__("FUN_08e29c08");
    int responseNav_UserInterfaceLanguage(CNavLanguage &language, unsigned char &state) __asm__("FUN_08e29d24");
    int responseNav_DiskInfo(CNavDiskList &disks) __asm__("FUN_08e2a030");
    int responseNav_ChangedDiskInfo(CNavDiskList &disks, int &changedId) __asm__("FUN_08e2a108");
    int responseNav_DateTime(CNavDateTime &dateTime) __asm__("FUN_08e2a1e8");
    int responseNav_VersionInfo(CNavSoftwareVersion &version) __asm__("FUN_08e2a318");
    int responseNav_DatabaseLanguage(CNavLanguage &language, unsigned char &state) __asm__("FUN_08e29e60");

private:
    CNavExLogdevStatusControlClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
