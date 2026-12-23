/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13SotNavigationC1Ev=0x08f3ddb0 _ZN7SotTaskC2Ev=0x08f3e718 _ZN7AcdTripC1Ev=0x08f3d164 _ZTV13SotNavigation=0x094666d4 _ZN8SotInputC1Ev=0x08f41c98 _ZN16SotPositionQueueC1Ev=0x08f3ac38 _ZN14CCISSotGpsMostC1Ev=0x08f3ba0c _ZN10SotHistoryC1Ev=0x08f3740c _ZN12SotReadinessC1Ev=0x08f42ddc _ZN14SotTraceStreamC1EP13STraceChannelPcj=0x08269228 memset=0x0804b7cc strncmp=0x0804b0cc strtol=0x0804a400 */
#include "SotTrace.h"
#include "SotNavigation.h"

extern "C" int strncmp(const char *left, const char *right, unsigned int size);
extern "C" long strtol(const char *text, char **end, int base);

extern char traceBuffer[] __asm__("d_09d6fcb8");
extern char commandOutput[] __asm__("d_09d6fc38");
extern const char s_version[] __asm__("s_09926034");
extern const char s_waiting[] __asm__("s_09926048");
extern const char s_powerUp[] __asm__("s_09926060");
extern const char s_notStarted[] __asm__("s_09926094");
extern const char s_noCommand[] __asm__("s_099260bc");
extern const char s_sot[] __asm__("s_0992602c");
extern const char s_notForSot[] __asm__("s_099260d0");
extern const char s_positions[] __asm__("s_099260f0");
extern const char s_wayPoints[] __asm__("s_099260f8");
extern const char s_gps[] __asm__("s_09926100");
extern const char s_unknownCommand[] __asm__("s_09926108");

int hasPowerFlag(int flag) __asm__("FUN_08f3dd84");
void acknowledgePowerState(int state) __asm__("FUN_08ec969c");
int sleep(int milliseconds) __asm__("FUN_08e880d8");
const char *sotVersion() __asm__("FUN_08f456b4");
const char *sotDate() __asm__("FUN_08f456c8");

SotNavigation::SotNavigation()
    : m_moduleCount(0), m_isStarted(0), m_debugStream(&sotDebug, traceBuffer, 256),
      m_warningStream(&sotWarning, traceBuffer, 256), m_errorStream(&sotError, traceBuffer, 256)
{
    memset(m_modules, 0, sizeof(m_modules));
    int count = 0;
    m_modules[count++] = &m_positions;
    m_modules[count++] = &m_gps;
    m_modules[count++] = &m_history;
    m_modules[count++] = &m_acd;
    m_moduleCount = count;
}

void SotNavigation::start()
{
    m_readiness.start();
    configureTraces();
    for (int i = 0; i < m_moduleCount; i++)
        m_modules[i]->start(this);
    m_isStarted = 1;
    const char *version = sotVersion();
    sotTrace(&sotDebug, s_version, version, sotDate());
}

void SotNavigation::waitForPower()
{
    if (!hasPowerFlag(4))
        return;
    for (int i = 0; i < m_moduleCount; i++)
        m_modules[i]->finish();
    acknowledgePowerState(128);
    m_readiness.restart();
    short count = 0;
    do {
        if ((short)(count % 10) == 0)
            sotTrace(&sotDebug, s_waiting);
        count++;
        sleep(100);
    } while (hasPowerFlag(4));
    sotTrace(&sotError, s_powerUp);
    m_readiness.start();
}

void SotNavigation::run()
{
    int i;
    if (!m_isStarted) {
        start();
        sotTrace(&sotError, s_notStarted);
    }
    for (;;) {
        if (m_input.isNew()) {
            m_input.read();
            if (m_input.isRead()) {
                for (i = 0; i < m_moduleCount; i++)
                    m_modules[i]->process();
            }
        }
        m_readiness.update();
        if (m_readiness.isReady()) {
            for (i = 0; i < m_moduleCount; i++)
                m_modules[i]->publish();
        }
        waitForPower();
        sleep(10);
    }
}

const char *SotNavigation::handleCommand(const char *command)
{
    if (!command)
        return s_noCommand;
    int isForSot = strncmp(command, s_sot, 3);
    if (isForSot)
        return s_notForSot;
    char digit[2];
    digit[0] = command[4];
    digit[1] = isForSot;
    int id = strtol(digit, 0, 10);
    if (!strncmp(command, s_positions, 4) && m_positions.handleCommand(id, command, commandOutput, 128))
        return commandOutput;
    if (!strncmp(command, s_wayPoints, 4) && m_history.handleCommand(id, command, commandOutput, 128))
        return commandOutput;
    if (!strncmp(command, s_gps, 4) && m_gps.handleCommand(id, command, commandOutput, 128))
        return commandOutput;
    return s_unknownCommand;
}
