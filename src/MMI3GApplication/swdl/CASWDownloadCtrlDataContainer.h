#ifndef CASWDOWNLOADCTRLDATACONTAINER_H
#define CASWDOWNLOADCTRLDATACONTAINER_H

#pragma interface

#include "CSwdlStringVector.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CSwdlMmiControl {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void setBoloMode(int bolo, int restart);
};

class CSwdlDevice {
public:
    CSwdlString name() const __asm__("FUN_08609eac");
    unsigned char hardware() const { return m_hardware; }

private:
    int m_0;
    CSwdlString m_name;
    unsigned char m_hardware;
};

class CSwdlDeviceVector {
public:
    int count() const __asm__("FUN_0860ead8");
    const CSwdlDevice &operator[](int i) const __asm__("FUN_0860fea4");
};

class CSwdlMetaInfo {
public:
    int isSet(const CSwdlString &key) const __asm__("FUN_086e19e4");
    CSwdlString sectionName(const CSwdlString &section) const __asm__("FUN_086dfaa8");
    int find(const CSwdlString &section) const __asm__("FUN_086dfdd0");
    int hasDigitalRight(const CSwdlString &right) const __asm__("FUN_086e0168");
    CSwdlString value(const CSwdlString &section, const CSwdlString &key) const __asm__("FUN_086e149c");
    CSwdlString value(int section, const CSwdlString &key) const __asm__("FUN_086e12cc");
    int findNext(const CSwdlString &device, const CSwdlString &module, int hardware, const CSwdlString &variant,
                 const CSwdlString &type) const __asm__("FUN_086dfe60");
    void rewind() const { m_cursor = 0; }

private:
    int m_0[7];
    mutable int m_cursor;
};

class CASWDLFileCopyInfoContainer;

class CASWDLDependencyContainer {
public:
    void addInstalled(const CHBString &module, const CHBString &version) __asm__("FUN_0868b2f4");
    void addAvailable(const CHBString &module, const CHBString &version) __asm__("FUN_0868b3e0");
    void addInstalledRequirement(const CHBString &module, const CHBString &component, const CHBString &version)
        __asm__("FUN_0868be30");
    void addAvailableRequirement(const CHBString &module, const CHBString &component, const CHBString &version)
        __asm__("FUN_0868bf50");
    void clear() __asm__("FUN_0868bac4");
};

class CASWDownloadCtrlDataContainer {
public:
    static CASWDownloadCtrlDataContainer *instance() __asm__("FUN_08681224");
    int phase() const __asm__("FUN_08674a6c");
    int isBoloMode() const __asm__("FUN_0867c7d0");
    CSwdlMmiControl *mmiControl() const __asm__("FUN_08677100");
    const CSwdlMetaInfo *metaInfo() const __asm__("FUN_08677a48");
    CASWDLFileCopyInfoContainer *fileCopyInfos() const __asm__("FUN_08676dbc");
    CASWDLDependencyContainer *dependencies() const __asm__("FUN_08676e40");
    void updateDependencies() __asm__("FUN_0867f168");
    int bootDevice() const __asm__("FUN_0867b77c");
    int metaInfoCrc() const __asm__("FUN_08676a8c");
    void setError(const CSwdlString &device, int error, const CSwdlString &detail, int extra) __asm__("FUN_08688f70");
    CSwdlStringVector failedDevices() const __asm__("FUN_086807d4");
    CSwdlString finalizePath() const __asm__("FUN_0867516c");
    int isDowngradeAllowed() const __asm__("FUN_0867bf0c");
    CSwdlString mediumPath() const __asm__("FUN_086750d8");
    CSwdlString timeString() const __asm__("FUN_08676ae8");
    const CSwdlDeviceVector &devices() const __asm__("FUN_08676c88");
    int addExpectedDevice(const CSwdlString &name) __asm__("FUN_0868076c");
    const CSwdlStringVector &lameClients() const { return m_lameClients; }

private:
    char m_0[0x378];
    CSwdlStringVector m_lameClients;
};

#endif
