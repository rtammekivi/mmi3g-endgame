/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
#include "CGrmTask.h"
#include "navTrace.h"

extern char taskTrace[] __asm__("d_09b0dac8");
extern char taskWarningTrace[] __asm__("d_09b0dae8");
extern char taskSignal[] __asm__("d_09b0dac0");
extern const char s_waitDatabase[] __asm__("s_0941c188");
extern const char s_version[] __asm__("s_0941c448");
extern const char s_notInitialized[] __asm__("s_0941c478");
extern const char s_waitPowerUp[] __asm__("s_0941cc1c");

int sleep(int milliseconds) __asm__("FUN_08e880d8");
void databaseChanged() __asm__("FUN_08eac424");
void suspendRoutes(CRouteManager *routes) __asm__("FUN_081fd4fa");
int processRoutes(CRouteManager *routes, int tick) __asm__("FUN_081fff44");
void waitForSignal(int milliseconds, void *signal) __asm__("FUN_08e85a60");
const char *grmVersion() __asm__("FUN_0822826c");
const char *grmBuildDate() __asm__("FUN_08228280");
void acknowledgePowerState(int state) __asm__("FUN_08ec969c");
int isPoweredDown() __asm__("FUN_08ec965c");

void CGrmTask::waitForDatabase(int wait)
{
    if (wait && !m_database.isAvailable()) {
        suspendRoutes(m_routes);
        short count = 0;
        do {
            if (count % 10 == 0)
                navTrace(taskTrace, s_waitDatabase);
            count++;
            sleep(100);
            m_database.refresh();
        } while (!m_database.isAvailable());
        databaseChanged();
    }
}

void CGrmTask::initialize()
{
    m_database.open();
    while (!m_database.isAvailable()) {
        sleep(10);
        m_database.refresh();
    }
    databaseChanged();
    openRoutes();
    m_initialized = 1;
    const char *version = grmVersion();
    navPrint(s_version, version, grmBuildDate());
}

void CGrmTask::run()
{
    int timeout = 50;
    int wait = 0;
    if (!m_initialized) {
        initialize();
        navTrace(taskWarningTrace, s_notInitialized);
    }
    int available = 1;
    for (int tick = 0;; tick++) {
        m_database.refresh();
        if (m_database.isAvailable()) {
            if (!available) {
                databaseChanged();
                available = 1;
            }
            if (processRoutes(m_routes, tick))
                timeout = 10;
            else
                timeout = 50;
            wait = 1;
        } else {
            available = 0;
        }
        waitForSignal(timeout, taskSignal);
        if ((tick & 7) == 0) {
            processRequests();
            waitForDatabase(wait);
        } else if (timeout > 20) {
            processRequests();
        }
    }
}

void waitForPowerUp()
{
    short count = 0;
    do {
        if (count % 10 == 0) {
            acknowledgePowerState(256);
            navTrace(taskTrace, s_waitPowerUp);
        }
        count++;
        sleep(100);
    } while (isPoweredDown());
}
