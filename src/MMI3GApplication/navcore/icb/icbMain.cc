/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: atomic_set_value=0x0804b36c memset=0x0804b7cc strtol=0x0804a400 stricmp=0x0804a764 */
#include "icbMessages.h"

enum { COUNTER_COUNT = 5, STATISTICS_TIME = 6000, STATISTICS_INTERVAL = 31, CHARACTER_NUMBER = 4, ICB_OPTION = 3 };

extern const unsigned char s_characterTypes[] __asm__("d_098758f5");
extern const char s_started[] __asm__("s_0989e714");
extern const char s_version[] __asm__("s_0989e740");
extern const char s_registerIcb[] __asm__("s_0989e754");
extern const char s_icb[] __asm__("s_0989e768");
extern const char s_registerLevel[] __asm__("s_0989e76c");
extern const char s_debugLevel[] __asm__("s_0989e784");
extern const char s_badSpeech[] __asm__("d_0989e78c");
extern const char s_statistics[] __asm__("s_0989e7c0");
extern const char s_counter[] __asm__("s_0989e7d0");
extern const char s_noText[] __asm__("d_0989e840");
extern const char s_off[] __asm__("s_0989e844");
extern const char s_accepted[] __asm__("s_0989e848");

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int strtol(const char *text, char **end, int base);
extern "C" int stricmp(const char *first, const char *second);

typedef const char *(*SIcbCommand)(const char *line, int key);

const char *versionName() __asm__("FUN_08ecad74");
const char *versionDate() __asm__("FUN_08ecad88");
void readVersionText(char *text) __asm__("FUN_08e84c7c");
void addCommand(const char *name, SIcbCommand command) __asm__("FUN_08e85280");
void initClock() __asm__("FUN_08ecabd4");
int speechState() __asm__("FUN_082f1e20");
void idleStep() __asm__("FUN_08eca028");
short timeStep() __asm__("FUN_08ecad4c");
short clockStep() __asm__("FUN_08ecacb4");
int waitTime(int time) __asm__("FUN_08e880d8");
void yieldTask() __asm__("FUN_08e87c24");
int isTraced(STraceChannel *channel) __asm__("FUN_08e8319c");
const char *setIcbLevel(int level) __asm__("FUN_08ecad9c");
void icbMain() __asm__("FUN_08eca984");
const char *icbCommand(const char *line, int key) __asm__("FUN_08ecade8");
const char *debugLevelCommand(const char *line, int key) __asm__("FUN_08ecb1e0");

static inline int isNoNumber(char character)
{
    return (s_characterTypes[(unsigned char)character] >> 2 ^ 1) & 1;
}

void icbMain()
{
    int counters[COUNTER_COUNT];
    char version[68];
    icbTrace(&traceIcb, s_started, readClock());
    const char *name = versionName();
    icbTrace(&traceIcb, s_version, name, versionDate());
    readVersionText(version);
    icbTrace(&traceIcb, s_registerIcb);
    addCommand(s_icb, icbCommand);
    icbTrace(&traceIcb, s_registerLevel);
    addCommand(s_debugLevel, debugLevelCommand);
    atomic_set_value(&navFlags, 1);
    initClock();
    memset(counters, 0, sizeof counters);
    int statisticsTime = readClock();
    for (unsigned step = 0;; step++) {
        int received = (short)receiveMessages();
        int state = speechState();
        switch (state) {
        case 0:
            break;
        case -1:
            speechChanged(3);
            break;
        case 1:
            speechChanged(1);
            break;
        default:
            icbTrace(&traceIcb, s_badSpeech, state);
            break;
        }
        powerStatusStep();
        idleStep();
        powerDownStep();
        short work = received;
        work += checkGpsTime();
        work += timeStep();
        int sum = work + clockStep();
        switch ((short)sum) {
        case 0:
            counters[0]++;
            waitTime(5);
            break;
        case 1:
            counters[1]++;
            waitTime(2);
            break;
        case 2:
            counters[2]++;
            waitTime(1);
            break;
        case 3:
            counters[3]++;
            yieldTask();
            break;
        default:
            counters[4]++;
            break;
        }
        if (!(step & STATISTICS_INTERVAL) && s_icbDebugLevel && isTraced(&traceIcbDebug)) {
            int now = readClock();
            if (now - statisticsTime > STATISTICS_TIME) {
                icbTrace(&traceIcbDebug, s_statistics);
                for (unsigned i = 0; i < COUNTER_COUNT; i++)
                    icbTrace(&traceIcbDebug, s_counter, i, counters[i]);
                statisticsTime = now;
            }
        }
    }
}

const char *icbCommand(const char *line, int key)
{
    if (!line)
        return s_noText;
    const char *option = line + ICB_OPTION;
    if (!stricmp(option, s_off)) {
        requestPowerDown(readClock());
        return s_accepted;
    }
    while (*option && isNoNumber(*option))
        option++;
    return setIcbLevel(strtol(option, 0, 0));
}
