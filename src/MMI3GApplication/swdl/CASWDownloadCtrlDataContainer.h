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
    virtual const CSwdlString &hardwareVersion() const;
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

int toDeviceInfoState(int state) __asm__("FUN_086c4ea0");
int combinedState(int a, int b) __asm__("FUN_086c4ff0");

class CSwdlModule {
public:
    CSwdlString name() const __asm__("FUN_08609e88");
};

class CSwdlModuleVector {
public:
    const CSwdlModule &operator[](int i) const __asm__("FUN_08610208");
    CSwdlModule &operator[](int i) __asm__("FUN_08644e04");

private:
    int m_0[24];
};

class CSwdlDevice {
public:
    CSwdlString name() const __asm__("FUN_08609eac");
    CSwdlString displayName() const __asm__("FUN_08659c30");
    unsigned char hardware() const { return m_hardware; }
    const CSwdlModuleVector &modules() const { return m_modules; }
    int state() const { return m_state; }

private:
    int m_0;
    CSwdlString m_name;
    unsigned char m_hardware;
    int m_14[14];
    CSwdlModuleVector m_modules;
    int m_state;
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
    CSwdlString sectionName(int section) const __asm__("FUN_086dfb38");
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

struct CASWDLFileCopyInfo;

class CSwdlDeviceAccess {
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
    virtual void setSelectedFile(int file);
};

class CASWDLUpdateResult {
public:
    int state(unsigned &installed, unsigned &target, unsigned &available, int *detail) const __asm__("FUN_08655b7c");

    CSwdlString m_device;
    CSwdlString m_module;
    int m_deviceIndex;
    unsigned char m_hardware;
    int m_isApplication;
    unsigned m_installed;
    unsigned m_target;
    unsigned m_available;
    int m_30[10];
    int m_updated;
    int m_expectedLanguage;
    int m_60[3];
    int m_language;
    int m_70[3];
    int m_isCancelled;
    int m_isSkipped;
};

int copyResult(const CASWDLFileCopyInfo &info) __asm__("FUN_0865143e");
int combinedResult(int a, int b) __asm__("FUN_08655e38");

class CASWDLUpdateResultVector {
public:
    unsigned count() const __asm__("FUN_08651870");
    CASWDLUpdateResult &operator[](int i) __asm__("FUN_086519cc");
    const CASWDLUpdateResult &operator[](int i) const __asm__("FUN_086519e4");
};

struct CASWDLErrorInfo {
    int m_0[3];
    CSwdlString m_device;
    int m_18[4];
    int m_error;
};

class CASWDLErrorInfoPtr {
public:
    int isValid() const __asm__("FUN_0865142e");
    CASWDLErrorInfo *operator->() const __asm__("FUN_08651548");
};

class CASWDLErrorInfoVector {
public:
    int count() const __asm__("FUN_08651880");
    const CASWDLErrorInfoPtr &operator[](int i) const __asm__("FUN_08652548");
};

class CASWDLFileCopyInfoContainer;
class CASWDLFileCopyManager;
struct CASWDLFileCopyInfo;

class CASWDLDependencyContainer {
public:
    void addInstalled(const CHBString &module, const CHBString &version) __asm__("FUN_0868b2f4");
    void addAvailable(const CHBString &module, const CHBString &version) __asm__("FUN_0868b3e0");
    void addInstalledRequirement(const CHBString &module, const CHBString &component, const CHBString &version)
        __asm__("FUN_0868be30");
    void addAvailableRequirement(const CHBString &module, const CHBString &component, const CHBString &version)
        __asm__("FUN_0868bf50");
    void clear() __asm__("FUN_0868bac4");
    int stateOf(const CASWDLFileCopyInfo &info, int state) const __asm__("FUN_0868a8e0");
    int stateOf(const CSwdlDevice &device, const CSwdlModule &module, int isTarget, int state) const __asm__("FUN_0868a9e8");
    int stateOf(const CSwdlDevice &device, const CSwdlModule &module, int state) const __asm__("FUN_0868ab04");
    int stateOf(const CSwdlDevice &device, int state) const __asm__("FUN_0868abb8");
};

class CASWDownloadCtrlDataContainer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual int moduleCount(int device);
    virtual void selectModule(unsigned char module);
    virtual int selectedModule();
    virtual CSwdlString moduleName(signed char module, int device);
    virtual unsigned char moduleHardware(signed char module, int device);
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual int moduleState(signed char module, int device);
    virtual unsigned installedVersion();
    virtual unsigned installedTargetVersion();
    virtual int installedState();
    virtual unsigned availableVersion();
    virtual unsigned availableTargetVersion();
    virtual int availableState();
    virtual int isNoExclusiveBoloUpdate(const CSwdlString &module);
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
    CASWDLFileCopyManager *fileCopyManager() const __asm__("FUN_08676d34");
    int selectedDevice() const __asm__("FUN_08675604");
    void selectDevice(unsigned char device) __asm__("FUN_086755a4");
    int isStarted() const __asm__("FUN_0867bf88");
    int toggleSelection(unsigned char mode) __asm__("FUN_0867e494");
    void setSummaryDeviceIndex(unsigned char index) __asm__("FUN_086768d4");
    void setSummaryDevice(const CSwdlString &device) __asm__("FUN_086766e0");
    void setSummaryDeviceNumber(int number) __asm__("FUN_0867674c");
    CSwdlString summaryDevice() const __asm__("FUN_08676808");
    int summaryDeviceNumber() const __asm__("FUN_086767ac");
    void setFileType(const CSwdlString &type) __asm__("FUN_086754c8");
    void setFileIndex(int index) __asm__("FUN_08675468");
    CSwdlString fileType() const __asm__("FUN_08675534");
    int isSkipped(const CSwdlString &device, int number) const __asm__("FUN_0867d88c");
    const CASWDLErrorInfoVector &errors() const __asm__("FUN_08688164");
    CASWDLUpdateResultVector &updateResults() const __asm__("FUN_08677f14");
    CSwdlDeviceAccess &deviceAccess() { return m_deviceAccess; }
    CSwdlString preConditionFile() const __asm__("FUN_08686b78");
    CSwdlString conditionFile(const CSwdlString &name) const __asm__("FUN_0868685c");
    int updateMode() const __asm__("FUN_08676878");
    int addExpectedDevice(const CSwdlString &name) __asm__("FUN_0868076c");
    const CSwdlStringVector &lameClients() const { return m_lameClients; }

private:
    char m_4[0xc4];
    CSwdlDeviceAccess m_deviceAccess;
    char m_cc[0x2ac];
    CSwdlStringVector m_lameClients;
};

extern CASWDownloadCtrlDataContainer *dataContainer __asm__("d_09a394e4");

#endif
