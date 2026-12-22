/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-builtin-abs */
/* asmtree-syms: memset=0x0804b7cc abs=0x0804cdac __movstrSI12_i4=0x0804d180 */
#include "CSopTask.h"

enum { POWER_TASK = 4, DEBUG_TASK = 3, MAX_WAIT = 1499, OUTPUT_NO_START = 18 };

struct SDatabaseInfo {
    char m_version[32];
    char m_name[84];
};

extern int s_lastMileage __asm__("d_09a5bfec");
extern unsigned s_lastCycle __asm__("d_09a5bff0");
extern int s_lastCheck __asm__("d_09a5bff4");
extern const char s_restartDatabase[] __asm__("s_0991700c");
extern const char s_recreation[] __asm__("s_09917030");
extern const char s_databaseAccess[] __asm__("s_0991704c");
extern const char s_debugOff[] __asm__("s_0991706c");
extern const char s_waitPower[] __asm__("s_09917078");
extern const char s_powerUp[] __asm__("s_09917090");
extern const char s_debugLevel[] __asm__("s_099170a4");
extern const char s_restartEntry[] __asm__("s_099170bc");
extern const char s_noDatabaseInfo[] __asm__("s_099170e8");
extern const char s_databaseInfo[] __asm__("s_09917108");
extern const char s_waitedForJobs[] __asm__("s_0991712c");

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int abs(int value);

void sendCommand(const char *command, int isForced) __asm__("FUN_08eca2cc");
void acknowledgePower(int task) __asm__("FUN_08ec969c");
void powerIsUp() __asm__("FUN_08ed325c");
void updateTasks() __asm__("FUN_08ee0b9c");
void clearRoadCache() __asm__("FUN_08ee9270");
int readDatabaseInfo(SDatabaseInfo *info) __asm__("FUN_08ec0e5c");
int openJobs() __asm__("FUN_08ed32c8");

int CSopTask::checkDatabase()
{
    if (m_isDatabaseClosed) {
        if (isDatabaseChanging())
            return 1;
        m_hypotheses.reset(0);
        m_kernel.restart();
        unlockDatabase();
        closeDatabase();
        m_output.restart();
        if (!m_demo.isRunning()) {
            m_output.send();
            publish();
        }
        m_isDatabaseClosed = 0;
        releaseDatabaseAccess();
        posTrace(&tracePosRestart, s_restartDatabase);
        return 0;
    }
    if (isDatabaseChanging()) {
        posTrace(&tracePosError, s_recreation);
        return 1;
    }
    if (!hasDatabaseAccess())
        return 1;
    posTrace(&tracePosRestart, s_databaseAccess);
    if (openDatabase()) {
        lockDatabase();
        m_isDatabaseClosed = 1;
        m_database.open();
    }
    setLayerFilter(2);
    return 1;
}

int CSopTask::updateMileage()
{
    CPosSensors *sensors = &m_sensors;
    m_kernel.m_cycles++;
    m_output.m_cycle = sensors->cycle();
    if (s_lastMileage == sensors->mileage() && !m_isForced)
        return 0;
    if (s_lastMileage != sensors->mileage()) {
        s_lastMileage = sensors->mileage();
        int distance = m_distance;
        distance += abs(sensors->current()->m_distance);
        m_distance = distance;
        m_kernel.updateHeight();
    }
    if (!m_demo.isRunning()) {
        m_output.send();
        publish();
        positionChanged();
    }
    m_isForced = 0;
    return 1;
}

void CSopTask::waitForPower()
{
    if (isPowerDown(POWER_TASK)) {
        m_output.stop();
        sendCommand(s_debugOff, 1);
        acknowledgePower(POWER_TASK);
        short count = 0;
        do {
            short rest = count % 10;
            if (!rest)
                posTrace(&tracePos, s_waitPower);
            count++;
            m_messages.wait(100);
        } while (isPowerDown(POWER_TASK));
        posTrace(&tracePos, s_powerUp);
        powerIsUp();
        m_sensors.resume();
    }
}

int CSopTask::checkRestart()
{
    CPosSensors *sensors = &m_sensors;
    const unsigned short *cycle = &sensors->m_cycle;
    if (*cycle - s_lastCycle < 100 && (unsigned)(readClock() - s_lastCheck) < 100)
        return 1;
    s_lastCycle = *cycle;
    s_lastCheck = readClock();
    waitForPower();
    int level = debugLevel(DEBUG_TASK);
    if (m_debugLevel != level) {
        m_debugLevel = level;
        posTrace(&tracePos, s_debugLevel, level);
        sensors->setDebugLevel(m_debugLevel);
    }
    if (m_messages.isPositionEntered()) {
        posTrace(&tracePosRestart, s_restartEntry);
        m_output.stop();
        return 0;
    }
    updateTasks();
    return checkDatabase();
}

void CSopTask::init(int isWaiting)
{
    SDatabaseInfo info;
    memset(&m_output, 0, 484);
    memset(m_output.m_name, 0, sizeof m_output.m_name);
    m_output.m_state = 0;
    m_messages.send(&m_output);
    m_output.begin();
    checkDatabase();
    m_output.prepare();
    m_messages.receive();
    clearRoadCache();
    openDatabase();
    lockDatabase();
    setLayerFilter(2);
    if (readDatabaseInfo(&info) != 1)
        posTrace(&tracePosWarning, s_noDatabaseInfo);
    else
        posTrace(&tracePos, s_databaseInfo, info.m_name, info.m_version);
    m_kernel.init();
    m_hypotheses.init();
    m_heading.init();
    m_database.init();
    if (startMode() <= 1) {
        m_output.m_state = OUTPUT_NO_START;
        m_output.send();
        m_messages.setReady();
    } else {
        if (isWaiting) {
            int jobs = openJobs();
            if (jobs > 0) {
                int begin = readClock();
                int now = begin;
                while (openJobs() > 0 && now - begin <= MAX_WAIT) {
                    m_messages.wait(10);
                    now = readClock();
                }
                posTrace(&tracePos, s_waitedForJobs, now - begin, openJobs(), jobs);
            }
        }
        m_output.start();
    }
    m_messages.setReady();
}
