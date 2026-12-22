/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "navTrace.h"

const char *currentThreadName() __asm__("FUN_08e88010");
int currentThreadId() __asm__("FUN_08e87fc8");
int sleepMilliseconds(int time) __asm__("FUN_08e880d8");

template <class Engine>
static inline Engine *waitForEngine(Engine *volatile &instance, const char *unknown, const char *start, const char *end)
{
    if (!instance) {
        const char *thread = currentThreadName() ? currentThreadName() : unknown;
        navPrint(start, thread, currentThreadId());
        while (!instance)
            sleepMilliseconds(10);
        navPrint(end, thread, currentThreadId());
    }
    return instance;
}

extern const char s_unknownCWhereAmIEngine[] __asm__("s_0941df88");
extern const char s_startCWhereAmIEngine[] __asm__("s_0941df90");
extern const char s_endCWhereAmIEngine[] __asm__("s_0941dfe8");

class CWhereAmIEngine {
public:
    static CWhereAmIEngine *getInstance() __asm__("FUN_0820da94");

private:
    static CWhereAmIEngine *volatile s_instance __asm__("d_09a32a00");
};

CWhereAmIEngine *CWhereAmIEngine::getInstance()
{
    return waitForEngine(s_instance, s_unknownCWhereAmIEngine, s_startCWhereAmIEngine, s_endCWhereAmIEngine);
}

extern const char s_unknownCReorderTripDefinitionEngine[] __asm__("s_094205e4");
extern const char s_startCReorderTripDefinitionEngine[] __asm__("s_094205ec");
extern const char s_endCReorderTripDefinitionEngine[] __asm__("s_09420650");

class CReorderTripDefinitionEngine {
public:
    static CReorderTripDefinitionEngine *getInstance() __asm__("FUN_08219fd8");

private:
    static CReorderTripDefinitionEngine *volatile s_instance __asm__("d_09a32a10");
};

CReorderTripDefinitionEngine *CReorderTripDefinitionEngine::getInstance()
{
    return waitForEngine(s_instance, s_unknownCReorderTripDefinitionEngine, s_startCReorderTripDefinitionEngine, s_endCReorderTripDefinitionEngine);
}

extern const char s_unknownCPoiOnRouteEngine[] __asm__("s_09420fe0");
extern const char s_startCPoiOnRouteEngine[] __asm__("s_09420fe8");
extern const char s_endCPoiOnRouteEngine[] __asm__("s_09421044");

class CPoiOnRouteEngine {
public:
    static CPoiOnRouteEngine *getInstance() __asm__("FUN_0821b8e8");

private:
    static CPoiOnRouteEngine *volatile s_instance __asm__("d_09a32a14");
};

CPoiOnRouteEngine *CPoiOnRouteEngine::getInstance()
{
    return waitForEngine(s_instance, s_unknownCPoiOnRouteEngine, s_startCPoiOnRouteEngine, s_endCPoiOnRouteEngine);
}

extern const char s_unknownCMapRouteDisplayInfoEngine[] __asm__("s_09421300");
extern const char s_startCMapRouteDisplayInfoEngine[] __asm__("s_09421308");
extern const char s_endCMapRouteDisplayInfoEngine[] __asm__("s_09421364");

class CMapRouteDisplayInfoEngine {
public:
    static CMapRouteDisplayInfoEngine *getInstance() __asm__("FUN_0821ca58");

private:
    static CMapRouteDisplayInfoEngine *volatile s_instance __asm__("d_09a32a18");
};

CMapRouteDisplayInfoEngine *CMapRouteDisplayInfoEngine::getInstance()
{
    return waitForEngine(s_instance, s_unknownCMapRouteDisplayInfoEngine, s_startCMapRouteDisplayInfoEngine, s_endCMapRouteDisplayInfoEngine);
}

extern const char s_unknownCScoutEngine[] __asm__("s_09421ac4");
extern const char s_startCScoutEngine[] __asm__("s_09421acc");
extern const char s_endCScoutEngine[] __asm__("s_09421b24");

class CScoutEngine {
public:
    static CScoutEngine *getInstance() __asm__("FUN_0821dd68");

private:
    static CScoutEngine *volatile s_instance __asm__("d_09a32a1c");
};

CScoutEngine *CScoutEngine::getInstance()
{
    return waitForEngine(s_instance, s_unknownCScoutEngine, s_startCScoutEngine, s_endCScoutEngine);
}

extern const char s_unknownCManeuverListEngine[] __asm__("s_09422670");
extern const char s_startCManeuverListEngine[] __asm__("s_09422678");
extern const char s_endCManeuverListEngine[] __asm__("s_094226d4");

class CManeuverListEngine {
public:
    static CManeuverListEngine *getInstance() __asm__("FUN_0821ee54");

private:
    static CManeuverListEngine *volatile s_instance __asm__("d_09a32a24");
};

CManeuverListEngine *CManeuverListEngine::getInstance()
{
    return waitForEngine(s_instance, s_unknownCManeuverListEngine, s_startCManeuverListEngine, s_endCManeuverListEngine);
}
