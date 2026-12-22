#ifndef CASWDLSVMMANAGER_H
#define CASWDLSVMMANAGER_H

#pragma interface

#include "CASWDLSvmDtcInfo.h"
#include "CHBList.h"
#include "CSWDeviceList.h"

class CASWDownloadCtrlDataContainer;
class CHBErrorData;
class CSWNotifier;

class CHBErrorMemoryListener {
public:
    CHBErrorMemoryListener();
    virtual ~CHBErrorMemoryListener();
    virtual void onStatus(const CHBList<int> &codes, const int &state) = 0;
    virtual void onVersion() = 0;
    virtual void onAttach() = 0;
};

class CHBDiagnosisClient {
public:
    CHBDiagnosisClient();
    virtual ~CHBDiagnosisClient();

private:
    int m_4[3];
};

class CHBErrorMemory {
public:
    static CHBErrorMemory *attach(const char *name, CHBErrorMemoryListener *listener) __asm__("FUN_0902a3f0");
    void detach(CHBErrorMemoryListener *listener) __asm__("FUN_0902a420");
    void report(int code, const int &state, const CHBErrorData &data) __asm__("FUN_0902a538");
};

class CASWDLSvmTable {
public:
    CASWDLSvmTable(const CSWString &file, const CSWString &oldFile);
    ~CASWDLSvmTable();
    void setFiles(const CSWString &file, const CSWString &oldFile) __asm__("FUN_086d8bfc");
    bool isIgnored(CSWModule *module) __asm__("FUN_086d8fa0");
    int checkModule(CSWModule *module, CASWDLSvmDtcInfo *info) __asm__("FUN_086d9da0");
    int checkVersion(CSWModule *module, CASWDLSvmDtcInfo *info, CSWString &text) __asm__("FUN_086d9ec8");
    void setConfirmed(bool confirmed) __asm__("FUN_086da44c");
    void checkDevices(CSWDeviceList &devices, CASWDLSvmDtcInfo *info, CSWDeviceList &errors)
        __asm__("FUN_086da568");
    void collectErrors(CSWDeviceList &errors) __asm__("FUN_086da630");

private:
    char m_0[100];
};

class CASWDLSvmManager : public CHBErrorMemoryListener, public CHBDiagnosisClient {
public:
    CASWDLSvmManager();
    virtual ~CASWDLSvmManager();
    virtual void onStatus(const CHBList<int> &codes, const int &state);
    virtual void onVersion();
    virtual void onAttach();
    void setStatus(const CHBList<int> &codes, const int &state) __asm__("FUN_086c70c8");
    void removePersistentData() __asm__("FUN_086c5634");
    bool hasRandomValue() __asm__("FUN_086c570c");
    unsigned short randomValue() __asm__("FUN_086c579c");
    unsigned short ackValue() __asm__("FUN_086c5824");
    void reportStatus() __asm__("FUN_086c59b8");
    static int nextLogIndex(const CSWString &prefix) __asm__("FUN_086c5b70");
    static void writeLog(CSWDeviceList &written, CSWDeviceList &entries, const CSWString &prefix)
        __asm__("FUN_086c6060");
    void writeHistory() __asm__("FUN_086c64e4");
    void addError(const CSWString &text) __asm__("FUN_086c6530");
    bool writeAck(int value) __asm__("FUN_086c6570");
    bool confirm(const short &value) __asm__("FUN_086c6820");
    void saveRandomValue(unsigned short value) __asm__("FUN_086c6964");
    void saveNewRandomValue() __asm__("FUN_086c6b7c");
    void update() __asm__("FUN_086c6ca8");
    void checkDevice(const CSWString &id) __asm__("FUN_086c6cf0");
    bool checkAllDevices() __asm__("FUN_086c6eb8");

private:
    CASWDLSvmTable *m_table;
    CSWDeviceList m_devices;
    CSWDeviceList m_messages;
    CSWDeviceList m_written;
    CASWDownloadCtrlDataContainer *m_container;
    int m_isOk;
    CASWDLSvmDtcInfo *m_dtcInfo;
    CHBErrorMemory *m_errorMemory;
};

#endif
