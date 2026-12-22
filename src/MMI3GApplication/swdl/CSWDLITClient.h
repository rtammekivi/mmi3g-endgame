#ifndef CSWDLITCLIENT_H
#define CSWDLITCLIENT_H

#pragma interface

#include "CASWDLClient.h"
#include "CSGTelephonyDeviceSWUpdateClientBase.h"
#include "CSGVersionInfoClientClientBase.h"
#include "CSPSwdlDevCtrlClientBase.h"

enum CSWVersionType {
    HardwareVersion,
    SoftwareVersion
};

class CSWVersionInfo {
public:
    const CSWVersionType &type() const { return m_type; }

    CHBString m_name;
    CHBString m_version;
    CSWVersionType m_type;
};

class CSWVersionInfoList {
public:
    int count() const { return m_count; }
    const CSWVersionInfo &at(int index) const __asm__("FUN_084c2070");

private:
    int m_count;
};

class CSWDLITClient : public CASWDLClient,
                      public CSGTelephonyDeviceSWUpdateClientBase,
                      public CSGVersionInfoClientClientBase,
                      public CSPSwdlDevCtrlClientBase {
public:
    CSWDLITClient(int isNadAvailable);
    virtual ~CSWDLITClient();
    virtual void onDisconnected() __asm__("FUN_086ad804");
    virtual void requestDownload() __asm__("FUN_086ad4c8");
    virtual void onDownloadAborting() __asm__("FUN_086ad828");
    virtual void onStartApplication() __asm__("FUN_086ad9ec");
    virtual void onSystemFileOpened(unsigned char handle, int size) __asm__("FUN_086ad57c");
    virtual void onBlockExReceived(const void *data, int size, int position) __asm__("FUN_086ae9ec");
    virtual void onFileClosed() __asm__("FUN_086ad6fc");
    virtual void onTimer(const CSWTimer *timer) __asm__("FUN_086ade14");
    virtual void abortUpdate(unsigned char error) __asm__("FUN_086ad75c");
    virtual void responseStartUpdate(unsigned blockSize, const int &result) __asm__("FUN_086ae2e0");
    virtual void responseTransferData(const int &result) __asm__("FUN_086ae8dc");
    virtual void responseUpdateFinished(const int &result) __asm__("FUN_086ad85c");
    virtual void onProgressUpdate(const int &progress, const int &result) __asm__("FUN_086ad92c");
    virtual void responseInvalidUpdate(int id, int error) __asm__("FUN_086ad98c");
    virtual void responseVersionList(const CSWVersionInfoList &versions) __asm__("FUN_086aeb98");
    virtual void responseInvalidVersion(int id) __asm__("FUN_086ada40");
    virtual void requestVersionListFailed(int id, int error) __asm__("FUN_086adae8");
    virtual void onDownloadStateUpdate(const int &state, const int &result) __asm__("FUN_086addcc");

    void setNadAvailable(int isAvailable) __asm__("FUN_086adb90");

private:
    int errorOf(int result) __asm__("FUN_086ad6a0");
    bool saveHwVersion() __asm__("FUN_086adc0c");
    void transferData() __asm__("FUN_086ae42c");
    void updateModuleInfo() __asm__("FUN_086aea5c");

    unsigned m_transferSize;
    CASWDLByteList *m_block;
    const unsigned char *m_data;
    int m_requestedPosition;
    unsigned m_dataPosition;
    unsigned m_dataSize;
    unsigned m_cachePosition;
    unsigned m_transferred;
    int m_hasVersions;
    CSWTimer m_timer;
    CSWTimer m_versionTimer;
    int m_isDelayed;
    unsigned m_swVersion;
    unsigned m_hwVersion;
    int m_isSavePending;
    int m_state;
    int m_isAborting;
    unsigned char m_abortError;
    int m_isOpening;
    int m_isTransferring;
};

#endif
