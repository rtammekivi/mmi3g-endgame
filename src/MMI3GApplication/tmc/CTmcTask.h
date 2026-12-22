#ifndef CTMCTASK_H
#define CTMCTASK_H

#pragma interface

#include "CHBString.h"

class CTmcFilterList;
class CTmcSharedMemory;
class CTmcSource;
class CTmcStorageBase;
class CTmcStorageIdUpdates;
class CTmcEventCodeList;
class CTmcWindowConfiguration;

class CTmcTask {
public:
    CTmcTask(CTmcSharedMemory *memory, int priority, CTmcTask *parent);
    virtual ~CTmcTask();
    virtual void onUpdate(CTmcStorageIdUpdates &updates);
    virtual CTmcStorageBase *createStorage(int id, CTmcStorageBase *window);
    virtual void setState(int state);
    virtual void refresh();
    virtual void forceUpdate();
    virtual void insert(int hierarchy, CTmcTask *task);
    virtual void add(CTmcTask *task);
    virtual void v36();
    virtual void setBitmask(int bitmask);
    virtual void setRegion(int halfSideLength, int interval, int enableDistanceFilter);
    virtual void applyRegion();
    virtual void memInit(const int &address, const int &length, const int &pid, const CHBString &path, const int &offset)
        __asm__("FUN_080f96cc");
    virtual void v56();
    virtual CTmcSharedMemory *memory();

protected:
    CTmcSharedMemory *m_memory;
    int m_state;
    int m_priority;
    int m_data[5];
};

class CPTmcConfig {
public:
    virtual ~CPTmcConfig();
    virtual void createTasks(int country, CTmcSharedMemory *memory, CTmcTask **task) = 0;
    virtual void createFilters(CTmcFilterList *filters, CTmcSource *source, int country) = 0;
    virtual void eventCodes(CTmcEventCodeList &codes);
    virtual int maximumMessages();
};

#endif
