/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcMostChannel {
    int m_0[5];
    int m_isOpen;
};

struct STmcMostStore {
    STmcMostChannel *m_channel;
    const char *m_name;
    unsigned m_failures;
    unsigned m_limit;
    unsigned m_firstLimit;
};

extern const char textMost[] __asm__("s_09431e28");
extern const char textFailed[] __asm__("s_09431e30");
extern const char textNoStore[] __asm__("s_09431e50");

int navStorePut(STmcMostChannel *channel, const void *message, unsigned size, int flags) __asm__("FUN_08ea1938");
int navStoreIsEmpty(STmcMostChannel *channel) __asm__("FUN_08ea1cb4");
int tmcPowerFails() __asm__("FUN_082612b0");

int tmcStoreMost(STmcMostStore *store, const void *message, unsigned size, int wait) __asm__("FUN_0826ed20");
int tmcMostStoreState(STmcMostStore *store) __asm__("FUN_0826ee20");

int tmcStoreMost(STmcMostStore *store, const void *message, unsigned size, int wait)
{
    int result = -77;
    if (store) {
        int start = navTime();
        for (;;) {
            result = navStorePut(store->m_channel, message, size, 0);
            if (result >= 0)
                break;
            if (!wait)
                break;
            if (tmcPowerFails() && (unsigned)wait > 10)
                wait = 10;
            if (wait > 0 && navTime() - start > wait)
                break;
            navSleep(0);
        }
    }
    if (result < 0) {
        if (store) {
            if (++store->m_failures >= store->m_limit) {
                const char *name = store->m_name ? store->m_name : textMost;
                if (wait < 0)
                    navTrace(&tmcWarning, textFailed, name, result, store->m_failures);
                store->m_limit *= 2;
            }
        } else {
            navTrace(&tmcProblem, textNoStore);
        }
    } else {
        store->m_failures = 0;
        store->m_limit = store->m_firstLimit;
    }
    return result;
}

int tmcMostStoreState(STmcMostStore *store)
{
    int state = 0;
    if (store && store->m_channel && store->m_channel->m_isOpen)
        state = navStoreIsEmpty(store->m_channel) ? 2 : 1;
    return state;
}
