/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel engineTrace __asm__("d_09b9e814");
extern int engineLog __asm__("d_09874e68");
extern const char s_executeStart[] __asm__("s_09422cd0");
extern const char s_noAccess[] __asm__("s_09422cf4");
extern const char s_executeEnd[] __asm__("s_09422d20");

void logEvent(int log, const char *text) __asm__("FUN_08e89ac0");
void setResult(int way, int result) __asm__("FUN_0820db34");
void releaseWays() __asm__("FUN_0827d77c");
void releaseSegments() __asm__("FUN_0827d848");

class CDatabaseAccess {
public:
    void open() __asm__("FUN_08ebbc2c");
    int isOpen() __asm__("FUN_08ebbc9c");
};

struct CRouteDatabase {
    int m_values[2];
    CDatabaseAccess m_access;
};

class CRouteGuidance {
public:
    void setDatabase(CRouteDatabase *database) __asm__("FUN_0822605c");
    void update(int event, int way) __asm__("FUN_082264e8");
    void finish() __asm__("FUN_08224138");

private:
    int m_values[3535];
};

class CRouteListRunner {
public:
    void execute(int event, int way) __asm__("FUN_0822301c");

private:
    int m_value;
    CRouteGuidance m_guidance;
    CRouteDatabase m_database;
};

void CRouteListRunner::execute(int event, int way)
{
    logEvent(engineLog, s_executeStart);
    CRouteDatabase *database = &m_database;
    CDatabaseAccess *access = &database->m_access;
    access->open();
    if (access->isOpen()) {
        m_guidance.setDatabase(database);
        m_guidance.update(event, way);
    } else {
        navTrace(engineTrace, s_noAccess);
        setResult(way, -1);
    }
    m_guidance.finish();
    logEvent(engineLog, s_executeEnd);
    releaseWays();
    releaseSegments();
}

int readParentWay(int way, int *parent) __asm__("FUN_0827a864");
int isWayUsed(int way) __asm__("FUN_08282790");
int readWayLevel(int way, int *level) __asm__("FUN_0827a0f0");
int getNextWay(int way, int level) __asm__("FUN_08223b20");

inline int isLocalType(int type)
{
    return (type == (int)0x80000000) | (type == 0);
}

int getNextWay(int way, int level)
{
    int parent = 0x3ffff;
    int type = way & 0xf0000000;
    if (isLocalType(type) || type == (int)0x90000000) {
        if (!readParentWay(way, &parent) && isWayUsed(parent) && (parent & 0xf0000000) == 0x80000000) {
            int parentLevel = -1;
            if (!readWayLevel(parent, &parentLevel)) {
                if (level == parentLevel)
                    return parent;
                if (level < parentLevel && parentLevel >= 0)
                    return getNextWay(parent, level);
            }
        }
    }
    return way;
}
