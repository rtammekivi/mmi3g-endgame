#ifndef CASWDLCLIENT_H
#define CASWDLCLIENT_H

#pragma interface

#include "CHBNetBlockInformationClientBase.h"
#include "CSGMostSubsystemClientBase.h"
#include "CSGOnOffClientBase.h"
#include "CHBString.h"
#include "CSWString.h"
#include "CSWStringList.h"
#include "CSWTimer.h"

class CASWDLClient;
class CSWDataList;

class CASWDLByteList {
public:
    CASWDLByteList();
    CASWDLByteList(int size);
    ~CASWDLByteList();
    void fill(int from, const unsigned char &value) __asm__("FUN_08066840");
    void write(int position, int size, const unsigned char *data) __asm__("FUN_080669f4");
    int count() const { return m_count; }
    const unsigned char &at(int index) const __asm__("FUN_08085ef4");
    void append(const unsigned char &value) __asm__("FUN_08066ae0");

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CASWDLVersionList {
public:
    CASWDLVersionList();
    ~CASWDLVersionList();
    int count() const { return m_count; }
    const unsigned &at(int index) const __asm__("FUN_0806baf8");
    void append(const unsigned &value) __asm__("FUN_0806bec8");

private:
    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

class CASWDLClientProxy {
public:
    CASWDLClientProxy(CASWDLClient *client, int number, int flags);
    virtual ~CASWDLClientProxy();
    virtual int v2();
    virtual int v3();
    virtual int connect();
    virtual int reportDownloading(const CSWString &name);
    virtual int sendDeviceDescription(const CSWString &name, unsigned char number, int blockSize, int flags,
                                       int blockTime, int count, CSWDataList *modules);
    virtual int v7();
    virtual int v8();
    virtual int reportState(const CSWString &name, int state);
    virtual int v10();
    virtual int reportLameClient(const CSWString &name, unsigned char number, bool lame);
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int getMetaInfo(const CSWString &name, const CSWString &module, unsigned char type, bool complete);
    virtual int v17();
    virtual int closeFile(unsigned char handle);
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int getBlock(unsigned char handle, int number);
    virtual int v23();
    virtual int setUserInfo(int id, const CSWString &text);
    virtual int setProgress(int percent);
    virtual int v26();
    virtual int v27();
    virtual int keepAlive();
    virtual int v29();
    virtual int v30();
    virtual int setError(unsigned char error);

private:
    int m_4[30];
};

class CASWDLClientBase {
public:
    CASWDLClientBase();
    virtual ~CASWDLClientBase();
    virtual void onConnected() = 0;
    virtual void onDisconnected() = 0;
    virtual void requestDownload() = 0;
    virtual void onNormalOperation() = 0;
    virtual void onNormalOperationConfirmed() = 0;
    virtual void onPrepareDownload() = 0;
    virtual void onDownloadAborting() = 0;
    virtual void onDownloadModeEstablishing() = 0;
    virtual void onStartApplication() = 0;
    virtual void onDownloadAvailable() = 0;
    virtual void onDownloadModeEstablished() = 0;
    virtual void onDownloading() = 0;
    virtual int onDownloadFinished() = 0;
    virtual void onDownloadAborted() = 0;
    virtual void onRebooting() = 0;
    virtual void onFileOpened(unsigned char handle, int size) = 0;
    virtual void onSystemFileOpened(unsigned char handle, int size) = 0;
    virtual void onBlockReceived(const void *data, int size, int position) = 0;
    virtual void onBlockExReceived(const void *data, int size, int position) = 0;
    virtual void onFileClosed() = 0;
    virtual void onError(unsigned short function) = 0;
    virtual void onKeepAlive() = 0;
    virtual void onUserInfo() = 0;
    virtual void setDownloadFinished() = 0;
};

class CASWDLClient : public CASWDLClientBase,
                     public CHBNetBlockInformationClientBase,
                     public CSGOnOffClientBase,
                     public CSGMostSubsystemClientBase,
                     public CASWDLTimerListener {
public:
    CASWDLClient(const CHBString &name, unsigned char number, int mode, int flags, int blockSize);
    virtual ~CASWDLClient();
    virtual void onConnected() __asm__("FUN_086b1b8c");
    virtual void onDisconnected() __asm__("FUN_086b1bd4");
    virtual void onNormalOperation() __asm__("FUN_086b2f3c");
    virtual void onNormalOperationConfirmed() __asm__("FUN_086b235c");
    virtual void onPrepareDownload() __asm__("FUN_086b1620");
    virtual void onDownloadAborting() __asm__("FUN_086b1640");
    virtual void onDownloadModeEstablishing() __asm__("FUN_086b2eb8");
    virtual void onStartApplication() __asm__("FUN_086b2e78");
    virtual void onDownloadAvailable() __asm__("FUN_086b2224");
    virtual void onDownloadModeEstablished() __asm__("FUN_086b22e0");
    virtual void onDownloading() __asm__("FUN_086b2160");
    virtual int onDownloadFinished() __asm__("FUN_086b1840");
    virtual void onDownloadAborted() __asm__("FUN_086b16bc");
    virtual void onRebooting() __asm__("FUN_086b1700");
    virtual void onFileOpened(unsigned char handle, int size) __asm__("FUN_086b1774");
    virtual void onSystemFileOpened(unsigned char handle, int size) __asm__("FUN_086b172c");
    virtual void onBlockReceived(const void *data, int size, int position) __asm__("FUN_086b17bc");
    virtual void onBlockExReceived(const void *data, int size, int position) __asm__("FUN_086b17e8");
    virtual void onFileClosed() __asm__("FUN_086b1814");
    virtual void onError(unsigned short function) __asm__("FUN_086b2054");
    virtual void onKeepAlive() __asm__("FUN_086b18e4");
    virtual void onUserInfo() __asm__("FUN_086b192c");
    virtual void setDownloadFinished() __asm__("FUN_086b1fa4");
    virtual void onMostCommunicationStateUpdate(const int &state, const int &result) __asm__("FUN_086b1e5c");
    virtual void onOnOffStateUpdate(const int &state, const int &result) __asm__("FUN_086b1c2c");
    virtual void onMostNetworkStateUpdate(const int &state, const int &result) __asm__("FUN_086b1c80");
    virtual void onTimer(const CSWTimer *timer) __asm__("FUN_086b1d80");

    void openSystemFile(int module, bool partial) __asm__("FUN_086b2a78");
    void getBlock(int number) __asm__("FUN_086b19c4");
    void closeFile() __asm__("FUN_086b1a1c");
    void setErrorInfo(unsigned char error) __asm__("FUN_086b1870");
    void setUserInfo(int id, const CHBString &text) __asm__("FUN_086b1a6c");
    void setProgressBar(int percent) __asm__("FUN_086b1aec");
    void setKeepAlive() __asm__("FUN_086b1b40");
    void setRebooting() __asm__("FUN_086b194c");
    void setModuleInfo(const CSWStringList &names, const CASWDLByteList &types, const CASWDLVersionList &versions,
                       const CASWDLVersionList &sizes) __asm__("FUN_086b2b4c");
    int downloadStatus() __asm__("FUN_086b15c0");
    const char *identifier() __asm__("FUN_086b1d14");
    void sendDeviceDescription(int blocks) __asm__("FUN_086b2bd4");

protected:
    CASWDLClientProxy *m_proxy;
    CHBString m_name;
    unsigned char m_number;
    int m_mode;
    int m_flags;
    int m_blockSize;
    CSWStringList m_modules;
    CASWDLByteList m_types;
    CASWDLVersionList m_versions;
    CASWDLVersionList m_sizes;
    unsigned char m_handle;
    int m_fileSize;
    int m_connected;
    int m_downloading;
    int m_confirmed;
    int m_active;
    int m_aborting;
    int m_aborted;
    unsigned char m_pendingError;
    int m_onOffState;
    int m_networkDown;
    int m_blocks;
    int m_lame;
    CSWTimer m_connectTimer;
    CSWTimer m_mostTimer;
    unsigned char m_retries;
    unsigned char m_keepAliveCount;
};

#endif
