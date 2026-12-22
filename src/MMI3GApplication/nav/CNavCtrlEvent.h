#ifndef CNAVCTRLEVENT_H
#define CNAVCTRLEVENT_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

enum ENavResult {
    eResultOk = 0x200,
    eResultInvalid,
    eResultDataOk,
    eResultDataInvalid,
    eResultRequestError,
    eResultRequestBusy
};

inline int isStatusValid(int status)
{
    return status == 2;
}

class CNavRouteList {
public:
    CNavRouteList &operator=(const CNavRouteList &other) __asm__("FUN_0817dc8c");

private:
    int m_0[66];
};

class CNavDestinationList {
public:
    CNavDestinationList &operator=(const CNavDestinationList &other) __asm__("FUN_0816fe3c");

private:
    int m_0[29];
};

class CNavAppListener;
class CNavRouteMemoryListener;

class CNavAppCtrl {
public:
    static CNavAppCtrl *getInstance(const char *name) __asm__("FUN_0817550c");
    void request(unsigned id, CNavAppListener *listener) __asm__("FUN_08175598");
    int status() const { return m_etcStatus; }
    int isEtcOperable() const { return m_isEtcOperable; }

private:
    int m_0[44];

public:
    int m_isEtcOperable;

private:
    int m_180[1032];

public:
    int m_etcStatus;

private:
    int m_4312[102];

public:
    int m_destinationsStatus;

private:
    int m_4724[2];

public:
    int m_destinationsResult;

private:
    int m_4736[2];

public:
    CNavDestinationList m_destinations;
};

class CNavRouteMemoryCtrl {
public:
    static CNavRouteMemoryCtrl *getInstance(const char *name) __asm__("FUN_08dcc588");
    void request(unsigned id, CNavRouteMemoryListener *listener) __asm__("FUN_08dcc5e4");
    int requestRoutes(CNavRouteMemoryListener *listener, int mode) __asm__("FUN_08dcc6e0");

private:
    int m_0[62];

public:
    int m_routesStatus;

private:
    int m_252[69];

public:
    CNavRouteList m_routes;
};

class CNavAppEvent {
    int m_0[6];

public:
    int m_result;
    unsigned m_id;
};

class CNavRouteMemoryEvent {
    int m_0[5];

public:
    CNavRouteMemoryCtrl *m_source;
    int m_result;
    unsigned m_id;
    int isFrom(const CNavRouteMemoryCtrl *ctrl) const { return ctrl == m_source; }
    int isSentBy(const CNavRouteMemoryCtrl *ctrl) const { return m_source == ctrl; }
    CNavRouteMemoryCtrl *source() const { return m_source; }
};

class CNavAppListener {
public:
    CNavAppListener();
    virtual ~CNavAppListener();
    virtual void processEvent(const CNavAppEvent &event);

private:
    int m_4[3];
};

class CNavRouteMemoryListener {
public:
    CNavRouteMemoryListener();
    virtual ~CNavRouteMemoryListener();
    virtual void processEvent(const CNavRouteMemoryEvent &event);

private:
    int m_4[3];
};

#endif
