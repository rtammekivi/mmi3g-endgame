/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN15CReorderOptionsC1Eh=0x081fe5e4 */
#include "CHRINode.h"
#include "CNavDatabaseAccess.h"
#include "CReorderTripDefinition.h"
#include "navTrace.h"

extern char poiWarning[] __asm__("d_09b9e784");
extern char mapRouteWarning[] __asm__("d_09b9e7b4");
extern char maneuverWarning[] __asm__("d_09b9e7e4");
extern void *engineTiming __asm__("d_09874e68");
extern const char s_poiStart[] __asm__("s_0942109c");
extern const char s_poiNoAccess[] __asm__("s_094210c0");
extern const char s_poiEnd[] __asm__("s_094210ec");
extern const char s_mapRouteStart[] __asm__("s_094213bc");
extern const char s_mapRouteNoAccess[] __asm__("s_094213ec");
extern const char s_mapRouteEnd[] __asm__("s_09421420");
extern const char s_maneuverStart[] __asm__("s_09422730");
extern const char s_maneuverNoAccess[] __asm__("s_09422758");
extern const char s_maneuverEnd[] __asm__("s_09422784");

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");
void releaseSegmentCache() __asm__("FUN_0827d77c");
void releaseNodeCache() __asm__("FUN_0827d848");

#pragma interface

class CEngineListener {
public:
    void finish(int result) __asm__("FUN_0820db34");
};

class CGrmMostMsg {
public:
    void setState(int state) __asm__("FUN_0821a078");
};

struct SRouteRequest {
    char m_0[4160];
    CHRIWay *m_way;
};

class CReorderTripDefinitionEngine {
public:
    virtual void execute(SReorderRequest *request, CGrmMostMsg *message) __asm__("FUN_0821a08c");

private:
    CReorderTripDefinition m_definition;
    int m_3116[14];
    CNavDatabaseAccess m_access;
};

void CReorderTripDefinitionEngine::execute(SReorderRequest *request, CGrmMostMsg *message)
{
    if (m_access.acquire()) {
        CReorderOptions options((unsigned char)request->m_options);
        if (options.isSet(CReorderOptions::eShortestTour))
            m_access.useReducedLoad();
        else
            m_access.useFullLoad();
        m_definition.computeReorder(request, message);
    } else {
        message->setState(-1);
    }
    m_definition.clearCancelFlag();
}

class CPoiOnRouteCalculator {
public:
    void run(SRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821c8dc");
    void clearCancelFlag() __asm__("FUN_0821c184");

private:
    int m_data[11834];
};

class CPoiOnRouteEngine {
public:
    virtual void execute(SRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821b988");

private:
    CPoiOnRouteCalculator m_calculator;
    CNavDatabaseLock m_lock;
};

void CPoiOnRouteEngine::execute(SRouteRequest *request, CEngineListener *listener)
{
    traceTiming(engineTiming, s_poiStart);
    m_lock.request();
    if (m_lock.isGranted()) {
        if (request->m_way->isCurrent())
            raiseCalculationPriority();
        else
            lowerCalculationPriority();
        m_calculator.run(request, listener);
    } else {
        navTrace(poiWarning, s_poiNoAccess);
        listener->finish(-1);
    }
    m_calculator.clearCancelFlag();
    traceTiming(engineTiming, s_poiEnd);
    releaseSegmentCache();
    releaseNodeCache();
}

class CMapRouteDisplayInfoCalculator {
public:
    void run(SRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821d2f8");
    void clearCancelFlag() __asm__("FUN_0821d0c6");

private:
    int m_data[2510];
};

class CMapRouteDisplayInfoEngine {
public:
    virtual void execute(SRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821caf8");

private:
    CMapRouteDisplayInfoCalculator m_calculator;
    CNavDatabaseAccess m_access;
};

void CMapRouteDisplayInfoEngine::execute(SRouteRequest *request, CEngineListener *listener)
{
    traceTiming(engineTiming, s_mapRouteStart);
    if (m_access.acquire()) {
        lowerCalculationPriority();
        m_access.useReducedLoad();
        m_calculator.run(request, listener);
    } else {
        navTrace(mapRouteWarning, s_mapRouteNoAccess);
        listener->finish(-1);
    }
    m_calculator.clearCancelFlag();
    traceTiming(engineTiming, s_mapRouteEnd);
    releaseSegmentCache();
    releaseNodeCache();
}

class CManeuverListCalculator {
public:
    void run(SRouteRequest *request, CEngineListener *listener) __asm__("FUN_0822003c");

private:
    int m_data[25060];
};

class CManeuverListEngine {
public:
    virtual void execute(SRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821eef4");

private:
    CManeuverListCalculator m_calculator;
    CNavDatabaseLock m_lock;
};

void CManeuverListEngine::execute(SRouteRequest *request, CEngineListener *listener)
{
    traceTiming(engineTiming, s_maneuverStart);
    m_lock.request();
    if (m_lock.isGranted()) {
        if (request->m_way->isCurrent())
            raiseCalculationPriority();
        else
            lowerCalculationPriority();
        m_calculator.run(request, listener);
    } else {
        navTrace(maneuverWarning, s_maneuverNoAccess);
        listener->finish(-1);
    }
    traceTiming(engineTiming, s_maneuverEnd);
    releaseSegmentCache();
    releaseNodeCache();
}
