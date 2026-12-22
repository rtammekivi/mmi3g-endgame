#ifndef CIMPORTEXPORTFSM_H
#define CIMPORTEXPORTFSM_H

#pragma interface
#include "ImportExportAh.h"

class CHBTimerEvent {
public:
    int m_data[5];
    int m_timerId;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(const CHBTimerEvent &event) = 0;

private:
    int m_data[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);

private:
    int m_data[4];
};

int operator==(int timerId, const CHBTimer &timer) __asm__("FUN_080949b0");

class CImportExportFSMEvent;

class CImportExportFSMListener {
public:
    CImportExportFSMListener();
    virtual ~CImportExportFSMListener();
    virtual void processEvent(const CImportExportFSMEvent &event) = 0;
    void open() __asm__("FUN_085a1d98");

private:
    int m_data[3];
};

class CImportExportFSM : public CHBTimerListener, public CImportExportFSMListener {
public:
    enum { STATE_INIT = 1, STATE_IDLE = 3, STATE_IMPORT = 13, STATE_NONE = 14 };

    CImportExportFSM(ImportExportAh *handler);
    virtual ~CImportExportFSM();
    virtual void processEvent(const CHBTimerEvent &event);
    virtual void processEvent(const CImportExportFSMEvent &event);

private:
    void timeout() __asm__("FUN_085a2998");

    ImportExportAh *m_handler;
    int m_history[15];
    int m_state;
    int m_active;
    CHBTimer m_timer;
    int m_timeout;

public:
    CHBString m_fileName;
    int m_128;
    int m_132;
    CNavDestinationList m_lastDestinations;
    CNavRouteDataList m_memoryTours;
    CNavRouteDataList m_persistentRoute;
};

#endif
