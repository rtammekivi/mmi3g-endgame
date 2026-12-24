/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CSensorPhalanx.h"

extern const char g_simulation[] __asm__("s_09a1c550");
extern const char g_noGps[] __asm__("s_09a1c554");
extern const char g_useGps[] __asm__("s_09a1c55c");
extern const char g_reset[] __asm__("s_09a1c564");
extern const char g_resetDone[] __asm__("s_09a1c56c");
extern const char g_firstTemperature[] __asm__("s_09a1c594");

int hasWord(const char *text, const char *word) __asm__("FUN_08e7de38");

class CSimulatedKalman {
public:
    void reset(int isKept) __asm__("FUN_0937c6c0");
    void setFirstTemperature() __asm__("FUN_09376008");
};

static inline CSimulatedKalman *simulatedKalman()
{
    return (CSimulatedKalman *)&sensorPhalanx()->m_calibration;
}

class CSensorSimulation {
public:
    int execute(const char *command) __asm__("FUN_09382318");
};

int CSensorSimulation::execute(const char *command)
{
    if (!hasWord(command, g_simulation))
        return 0;
    if (hasWord(command, g_noGps)) {
        sensorPhalanx()->m_4292 = 1;
    } else if (hasWord(command, g_useGps)) {
        sensorPhalanx()->m_4292 = 0;
    } else if (hasWord(command, g_reset)) {
        sensorPhalanx()->trace(TRACE_IMPORTANT, g_resetDone);
        simulatedKalman()->reset(0);
        return 1;
    } else if (hasWord(command, g_firstTemperature)) {
        simulatedKalman()->setFirstTemperature();
    }
    return 1;
}
