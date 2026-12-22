#ifndef CNAVCTRLEVENT_H
#define CNAVCTRLEVENT_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CSPHNavAudiNG3Impl.h"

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
    const int &getMakePersistentResult(int &status) const
    {
        status = m_makePersistentStatus;
        return m_makePersistentResult;
    }

private:
    int m_0[26];

public:
    int m_isOperable;

private:
    int m_108[21];

public:
    int m_operableStatus;

private:
    int m_196;

public:
    int m_routeStatus;

private:
    int m_204[7];

public:
    int m_routeIndexStatus;

private:
    int m_236[3];

public:
    int m_routesStatus;
    int m_makePersistentStatus;

private:
    int m_256[8];

public:
    int m_makePersistentResult;

private:
    int m_292[15];

public:
    CRoute m_route;
    int m_routeIndex;

private:
    int m_492[9];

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
