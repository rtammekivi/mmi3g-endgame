#ifndef CASWDLSTARTAPPLISTUNFINISHEDDL_H
#define CASWDLSTARTAPPLISTUNFINISHEDDL_H

#pragma interface

#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWDeviceList.h"

int compareNames(const CSWString &left, const CSWString &right, bool ignoreCase) __asm__("FUN_086e36d8");

class CASWDLStartAppTimer {
public:
    virtual ~CASWDLStartAppTimer();
    virtual void onTimer();
    virtual void start();
    virtual void stop();
    virtual int isRunning();
};

class CASWDLStartAppSender {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int sendTo(const CSWString &name, int address, int function, int device);
    virtual void sendStart(int device);
};

class CASWDLUnfinishedEntry {
public:
    CASWDLUnfinishedEntry();
    int matches(const CSWModule &module) const
    {
        return compareNames(m_name, module.name(), true) == 0 && m_number == module.number();
    }

    CSWString m_name;
    int m_number;
    unsigned m_trials;
};

class CASWDLUnfinishedEntries {
public:
    virtual ~CASWDLUnfinishedEntries();
    int count() const __asm__("FUN_086c8884");
    CASWDLUnfinishedEntry &at(int index) __asm__("FUN_086c8b5c");
    const CASWDLUnfinishedEntry &at(int index) const __asm__("FUN_086c8c6c");
    void append(const CASWDLUnfinishedEntry &entry) __asm__("FUN_086c91d0");
    void removeAt(int index) __asm__("FUN_086c8ea8");

private:
    int m_4[8];
};

class CASWDLStartAppListUnfinishedDL {
public:
    virtual ~CASWDLStartAppListUnfinishedDL();
    CASWDLUnfinishedEntry *findEntryInTodoList(const CSWModule &module) __asm__("FUN_086c8b74");
    bool isDeviceInTodoList(const CSWModule &module) const __asm__("FUN_086c8c84");
    bool isDeviceInDoneList(const CSWModule &module) const __asm__("FUN_086c8d44");
    void removeDeviceFromTodoList(const CSWModule &module) __asm__("FUN_086c8ec0");
    void addToDoneList(const CSWModule &module) __asm__("FUN_086c91e8");
    void addToTodoList(const CSWModule &module) __asm__("FUN_086c96e0");
    void processNextTrial(CSWModule *module, bool isWaitAllowed) __asm__("FUN_086c92b8");
    void processNextDeviceInTodoList() __asm__("FUN_086c9490");
    void processDevice(CSWModule &module) __asm__("FUN_086c960c");
    void addEntry(CSWModule &module, bool isForced) __asm__("FUN_086c97b0");

private:
    CASWDLUnfinishedEntries m_done;
    CASWDLUnfinishedEntries m_todo;
    CASWDLStartAppTimer *m_timer;
    unsigned m_maxTrials;
    CASWDLStartAppSender *m_sender;
    int m_88;
    int m_isWaiting;
    int m_isStopped;
    CASWDownloadCtrlDataContainer *m_container;
    CSWDeviceInfo *m_deviceInfo;
};

#endif
