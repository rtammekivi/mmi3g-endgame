/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "CReorderTripDefinition.h"
#include "navTrace.h"

struct SDatabaseState {
    unsigned m_isOpen : 1;
    unsigned m_isLoaded : 1;
    unsigned m_2 : 30;
};

extern char reorderInfo[] __asm__("d_09b9e744");
extern const char s_dbmWaiting[] __asm__("s_0942077c");
extern const char s_dbmTimeout[] __asm__("s_094207c8");
extern const char s_dbmWaited[] __asm__("s_0942081c");
int hbSleep(int milliseconds) __asm__("FUN_08e880d8");
int databaseState() __asm__("FUN_08ebcc58");

int CReorderTripDefinition::waitForDbm()
{
    int ticks = 300;
    int state = databaseState();
    if ((!((SDatabaseState *)&state)->m_isLoaded & (ticks > 0)) && __builtin_expect(!m_isCancelled, 1)) {
        int count = 0;
        do {
            hbSleep(20);
            ticks--;
            count++;
            if (ticks % 20 == 0)
                navTrace(reorderInfo, s_dbmWaiting, count * 200, ticks, m_isCancelled, state);
            state = databaseState();
        } while ((!((SDatabaseState *)&state)->m_isLoaded & (ticks > 0)) && !m_isCancelled);
    }
    int isTimeout;
    if (ticks == 0) {
        navTrace(reorderInfo, s_dbmTimeout, 60000, ticks, m_isCancelled, state);
        isTimeout = 1;
    } else {
        navTrace(reorderInfo, s_dbmWaited, (300 - ticks) * 200, ticks, m_isCancelled, state);
        isTimeout = 0;
    }
    return isTimeout;
}
