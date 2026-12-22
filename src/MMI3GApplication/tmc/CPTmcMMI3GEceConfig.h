#ifndef CPTMCMMI3GECECONFIG_H
#define CPTMCMMI3GECECONFIG_H

#pragma interface

#include "CGTmcFilters.h"

class CTmcContext;
class CTmcTaskOwner;

class CTmcTask {
public:
    CTmcTask(CTmcContext *context, int priority, CTmcTask *parent);
    virtual ~CTmcTask();
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void add(CTmcTask *task);

private:
    CTmcContext *m_context;
    int m_state;
    int m_priority;
    int m_data[5];
};

class CTmcTaskBase {
public:
    virtual ~CTmcTaskBase();

private:
    int m_data[15];
};

class CTmcReceiveTask : public CTmcTaskBase, public CTmcTask {
public:
    CTmcReceiveTask(CTmcContext *context, int interval, int timeout, int priority, CTmcTask *parent);

private:
    int m_data[9];
};

class CPTmcConfig;

class CTmcFilterTask : public CTmcTaskBase, public CTmcTask {
public:
    CTmcFilterTask(CTmcTaskOwner *owner, CPTmcConfig *config, CTmcContext *context, int priority, int interval, CTmcTask *parent);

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

class CPTmcConfig {
public:
    virtual ~CPTmcConfig();
    virtual void createTasks(CTmcTaskOwner *owner, CTmcContext *context, CTmcTask **task) = 0;
    virtual void createFilters(CTmcFilterList *filters, CTmcSource *source, int country) = 0;
};

class CPTmcMMI3GEceConfig : public CPTmcConfig {
public:
    CPTmcMMI3GEceConfig();
    virtual ~CPTmcMMI3GEceConfig();
    virtual void createTasks(CTmcTaskOwner *owner, CTmcContext *context, CTmcTask **task);
    virtual void createFilters(CTmcFilterList *filters, CTmcSource *source, int country);

private:
    int nextCountry(int ownCountry) __asm__("FUN_08558ce8");
    CTmcStorageBase *createCountryFilters(int ownCountry) __asm__("FUN_08558fbc");

    int m_position;
    CTmcCountryList m_countries;
};

#endif
