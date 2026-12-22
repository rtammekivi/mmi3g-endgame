#ifndef CSPHSWDOWNLOADSTUBDEBUG_H
#define CSPHSWDOWNLOADSTUBDEBUG_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CHBTrace.h"

struct CSwdlHardwareVersion {
    CHBString m_name;
    int m_hardware;
    int m_boloVersion;
    int m_applicationVersion;
    int m_updateApplication;
    int m_updateBolo;
};

struct CSwdlDeviceConfiguration {
    CHBString m_name;
    int m_id;
    int m_currentLanguage;
    CHBList<CSwdlHardwareVersion> m_hardware;
    int m_selection;
    int m_targetLanguage;
};

template <> const CHBString &CHBList<CHBString>::operator[](int i) const;
template <> const int &CHBList<int>::operator[](int i) const __asm__("FUN_086346a0");
template <> const CSwdlHardwareVersion &CHBList<CSwdlHardwareVersion>::operator[](int i) const;
template <> const CSwdlDeviceConfiguration &CHBList<CSwdlDeviceConfiguration>::operator[](int i) const;

int hbPrintf(const char *fmt, ...) __asm__("FUN_08048fc4");

class CSPHSWDownloadStub {
public:
    virtual ~CSPHSWDownloadStub();
    virtual void slot2();
    virtual void slot3();
    virtual void updateSwConfiguration(const CHBList<CSwdlDeviceConfiguration> &configuration);
    virtual void updateDeviceInfo(const CSwdlDeviceConfiguration &device);
    virtual void slot6();
    virtual void updateDlServerInfo(const CHBList<int> &servers);
    virtual void updateDmState(const int &state);
    virtual void updateReleaseInfo(const CHBList<CHBString> &releases);
    virtual void updateDlSummary(const int &summary);
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void updateDlProgress(const CHBString &device, const int &progress, const int &userInfo,
                                  const CHBString &text);
};

class CSPHSWDownloadStubDebug : public CSPHSWDownloadStub {
public:
    CHBString toString(const CSwdlHardwareVersion &version) const __asm__("FUN_08633c58");
    CHBString toString(const CSwdlDeviceConfiguration &device) const __asm__("FUN_08633cb8");
    CHBString serverToString(const int &server) const __asm__("FUN_08633d6c");
    void setDmState(const int &state) __asm__("FUN_08633e08");
    void setDlSummary(const int &summary) __asm__("FUN_08633f64");
    void requestSetDlServer(const int &server) __asm__("FUN_08634024");
    void responseUpdateDlProgress(const CHBString &device, const int &progress, const int &userInfo,
                                  const CHBString &text, int print) __asm__("FUN_08634218");
    void requestSetDeviceInfo(const CSwdlDeviceConfiguration &device) __asm__("FUN_08634434");
    void setDeviceInfo(const CSwdlDeviceConfiguration &device) __asm__("FUN_08634504");
    void setReleaseInfo(const CHBList<CHBString> &releases) __asm__("FUN_086345e0");
    void setDlServerInfo(const CHBList<int> &servers) __asm__("FUN_086346d4");
    void setSwConfiguration(const CHBList<CSwdlDeviceConfiguration> &configuration) __asm__("FUN_086347e8");
};

#endif
