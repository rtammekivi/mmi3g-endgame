/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-regmove */
#include "CNavDatabaseAccess.h"
#include "navTrace.h"

extern char scoutTrace[] __asm__("d_09a5b6a4");
extern const char s_noWay[] __asm__("s_09421bd8");
extern const char s_noAccess[] __asm__("s_09421c68");

int *routeWay(int number) __asm__("FUN_08ecfe04");
void setWayType(int *way, int type) __asm__("FUN_08ecc7a2");
void setWayUsed(int *way) __asm__("FUN_08ecc7b6");

struct SScoutParameter {
    int m_0[44];
    unsigned m_priority;
};

struct SScoutWay {
    int m_number;
    int *m_way;
    int m_error;
};

void runScout(const SScoutParameter *parameter, SScoutWay *way) __asm__("FUN_08238b88");

class CScoutRun {
public:
    void run(const SScoutParameter *parameter, SScoutWay *way) __asm__("FUN_0821e628");
    void reset() __asm__("FUN_0821e4bc");
    int prepare(const SScoutParameter *parameter, SScoutWay *way) __asm__("FUN_0821e508");

private:
    CNavDatabaseAccess m_access;
};

int CScoutRun::prepare(const SScoutParameter *parameter, SScoutWay *way)
{
    int isPrepared = 1;
    reset();
    if (!way->m_way)
        way->m_way = routeWay(way->m_number);
    if (!way->m_way) {
        way->m_error = -1;
        navTrace(scoutTrace, s_noWay, -1, 124);
        isPrepared = 0;
    } else {
        setWayType(way->m_way, 3);
        if (m_access.acquire()) {
            switch (parameter->m_priority) {
            case 0:
                m_access.useFullLoad();
                raiseCalculationPriority();
                break;
            case 1:
                m_access.useFullLoad();
                setScoutPriority();
                break;
            case 2:
                m_access.useReducedLoad();
                setRouteListPriority();
                break;
            case 3:
                m_access.useReducedLoad();
                setBackgroundPriority();
                break;
            }
        } else {
            navTrace(scoutTrace, s_noAccess, -1, 156);
            isPrepared = 0;
        }
    }
    return isPrepared;
}

void CScoutRun::run(const SScoutParameter *parameter, SScoutWay *way)
{
    runScout(parameter, way);
    switch (way->m_error) {
    case 0:
        setWayType(way->m_way, 1);
        break;
    case -1:
    case -2:
    case -3:
        setWayUsed(way->m_way);
        break;
    }
}
