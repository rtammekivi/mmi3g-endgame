#ifndef CPTMCMMI3GECECONFIG_H
#define CPTMCMMI3GECECONFIG_H

#pragma interface

#include "CGTmcFilters.h"
#include "CTmcTask.h"

class CTmcTaskBase {
public:
    virtual ~CTmcTaskBase();

private:
    int m_data[15];
};

class CTmcReceiveTask : public CTmcTaskBase, public CTmcTask {
public:
    CTmcReceiveTask(CTmcSharedMemory *memory, int interval, int timeout, int priority, CTmcTask *parent);

private:
    int m_data[9];
};

class CTmcFilterTask : public CTmcTaskBase, public CTmcTask {
public:
    CTmcFilterTask(int country, CPTmcConfig *config, CTmcSharedMemory *memory, int priority, int interval, CTmcTask *parent);

private:
    int m_data[9];
};

class CTmcFilterList {
public:
    void append(CTmcStorageBase *filter) __asm__("FUN_08d614cc");
};

class CTmcCountryList {
public:
    CTmcCountryList();
    ~CTmcCountryList();
    int count() const { return m_count; }
    int &at(int i) __asm__("FUN_0806baf8");
    void append(const int &country) __asm__("FUN_0806bec8");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_growth;
};

class CPTmcMMI3GEceConfig : public CPTmcConfig {
public:
    CPTmcMMI3GEceConfig();
    virtual ~CPTmcMMI3GEceConfig();
    virtual void createTasks(int country, CTmcSharedMemory *memory, CTmcTask **task);
    virtual void createFilters(CTmcFilterList *filters, CTmcSource *source, int country);

private:
    int nextCountry(int ownCountry) __asm__("FUN_08558ce8");
    CTmcStorageBase *createCountryFilters(int ownCountry) __asm__("FUN_08558fbc");

    int m_position;
    CTmcCountryList m_countries;
};

#endif
