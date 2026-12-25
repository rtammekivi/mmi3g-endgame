#ifndef CASWDLSOURCE_H
#define CASWDLSOURCE_H

#pragma interface

#include "CHBString.h"
#include "CSGMediaDetectorClientBase.h"
#include "CSWString.h"
#include "CSWStringList.h"
#include "CSWThreadId.h"
#include "CSWTimer.h"

class CSWDeviceList;
class CSWDLSelection;
class CSWDLTestMD;

class CASWDLMountEvent {
public:
    char m_0[20];
    int m_result;
};

class CASWDLMountClient {
public:
    CASWDLMountClient();
    virtual ~CASWDLMountClient();
    virtual void onMountEvent(CASWDLMountEvent *event) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CASWDLSourceHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void onSourceAvailable(bool available);
    virtual void onCardsChanged(int cards);
};

class CSWMedium {
public:
    CHBString m_name;
    CHBString m_path;
    CHBString m_device;
};

class CSWMediaList {
public:
    CSWMediaList();
    ~CSWMediaList();
    CSWMediaList &operator=(const CSWMediaList &other) __asm__("FUN_08468290");
    int count() const { return m_count; }
    const CSWMedium &at(int index) const __asm__("FUN_0863596c");

private:
    int m_count;
    int m_4[5];
};

class CASWDLSource : public CSGMediaDetectorClientBase, public CASWDLMountClient, public CASWDLTimerListener {
public:
    CASWDLSource(CASWDLSourceHandler *handler, int testMode);
    virtual ~CASWDLSource();
    virtual void onMount(CASWDLMountEvent *event) __asm__("FUN_086a7500");
    virtual void onSourceTimer(const CSWTimer *timer) __asm__("FUN_086a5eb8");
    void onAllMedia(const CSWMediaList &media, const int &state) __asm__("FUN_086a8058");

    void start(const int &device, int useSubDirectory) __asm__("FUN_086a86b0");
    void startKind(const int &kind) __asm__("FUN_086a8c08");
    bool exportTo(CSWDeviceList &lines, int useSubDirectory, unsigned subDirectory, unsigned subDirectoryCount) __asm__("FUN_086a8c94");
    bool import(const CSWStringList &lines) __asm__("FUN_086a77a4");
    bool describe(int device, CHBString &text) __asm__("FUN_086a573c");
    void setReleasePath(const CSWString &path) __asm__("FUN_086a584c");
    void setSubDirectory(int index) __asm__("FUN_086a5978");

private:
    void setRootPath(const CSWString &path) __asm__("FUN_086a5c1c");
    bool isFinalizeTargetAvailable() __asm__("FUN_086a5c80");
    void notify(bool available) __asm__("FUN_086a5d64");
    void onMediaFound(CHBString path) __asm__("FUN_086a5dcc");
    void notifyCards() __asm__("FUN_086a685c");
    int findDevice(const CHBString &file) __asm__("FUN_086a6928");
    CHBString findFile(const CHBString &file) __asm__("FUN_086a6d64");
    CHBString findMedium(const int &device, const CHBString &rule) __asm__("FUN_086a7220");
    CHBString nextServer() __asm__("FUN_086a749c");
    CHBString firstServer() __asm__("FUN_086a8274");
    CHBString server() __asm__("FUN_086a843c");
    CHBString nfsPath() __asm__("FUN_086a552c");

    CHBString m_server;
    CHBString m_currentServer;
    CHBString m_nfsPath;
    int m_mounting;
    CHBString m_directory;
    unsigned short m_thread;
    CASWDLSourceHandler *m_handler;
    int m_device;
    CSWString m_path;
    CSWStringList m_servers;
    int m_serverIndex;
    CSWString m_releasePath;
    CSWString m_rootPath;
    int m_state;
    int m_active;
    int m_id;
    CSWTimer m_timer;
    CSWTimer m_cifsTimer;
    CSWTimer m_finalizeTimer;
    unsigned m_subDirectory;
    unsigned m_step;
    unsigned m_subDirectoryCount;
    int m_waiting;
    int m_useSubDirectory;
    CSWDLTestMD *m_testMD;
    CSWDLSelection *m_selection;
    CSWMediaList m_media;
    int m_testMode;
    CHBString m_cifsHost;
    CHBString m_cifsPassword;
    CHBString m_cifsUser;
    CHBString m_cifsShare;
    CHBString m_cifsMount;
    int m_cifsMounts;
};

#endif
