/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZGVZ11getDeadlinevE8deadline=0x09bf0040 _ZZ11getDeadlinevE8deadline=0x09bf0048 */
#include "CNavTrace.h"

extern const char s_startInit[] __asm__("s_09426444");
extern const char s_loadDatabase[] __asm__("s_09426460");
extern const char s_startState[] __asm__("s_0942646c");
extern const char s_openDatabases[] __asm__("s_0942647c");
extern const char s_endInit[] __asm__("s_09426494");
extern const char s_timeout[] __asm__("s_094264ac");
extern const char s_startTest[] __asm__("s_09426504");
extern const char s_endTest[] __asm__("s_09426518");

class CNdlJobQueue {
public:
    int process() __asm__("FUN_082376d0");
};

class CNdlLoader {
public:
    static CNdlLoader *instance() __asm__("FUN_08210c08");
    void load() __asm__("FUN_0823674c");
    int isAvailable() __asm__("FUN_082364f8");
    int isChanged() __asm__("FUN_08236070");
    int update() __asm__("FUN_08236b50");
    int openDatabases() __asm__("FUN_08236158");
};

extern const CNavTraceChannel ndlWarningTrace __asm__("d_09bf0010");
extern void *const startTiming __asm__("d_09874e6c");
extern int lastActiveTime __asm__("d_09a32a84");

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");
CNdlJobQueue *getJobQueue() __asm__("FUN_08235f4c");
void initJobQueue(CNdlJobQueue *queue) __asm__("FUN_082373b8");
int sleepMilliseconds(unsigned short milliseconds) __asm__("FUN_08e880d8");
int currentTime() __asm__("FUN_08e882c4");
int getInstallState(int isForced) __asm__("FUN_08eb2664");
int getMessageState(int type, int *phase) __asm__("FUN_08e8bcc0");
int getStartHeading(short *chunk, int *heading) __asm__("FUN_08ebcc84");

enum { LOADER_WAITS, LOADER_UPDATES, LOADER_OPENS, LOADER_RUNS, LOADER_TESTS };

class CCdmLoaderThread {
public:
    void run() __asm__("FUN_08238070");
    int getState() __asm__("FUN_08237f74");
    void enterState(int state) __asm__("FUN_08237fa8");

private:
    volatile int m_isReady;
    int m_state;
};

static inline int isEither(bool first, bool second)
{
    return first | second;
}

static inline const int &getDeadline()
{
    static int deadline = currentTime() + 1000;
    return deadline;
}

void CCdmLoaderThread::run()
{
    traceTiming(startTiming, s_startInit);
    CNdlLoader *loader = CNdlLoader::instance();
    CNdlJobQueue *queue = getJobQueue();
    int delay = 0;
    initJobQueue(queue);
    navTrace(ndlTrace, s_loadDatabase);
    loader->load();
    navTrace(ndlTrace, s_startState, getState());
    for (;;) {
        if (!loader->isAvailable())
            enterState(LOADER_WAITS);
        switch (getState()) {
        case LOADER_WAITS:
            if (getInstallState(0) == 3 && loader->isChanged()) {
                delay = 0;
                enterState(LOADER_UPDATES);
            }
            break;
        case LOADER_UPDATES: {
            int result = loader->update();
            if (result > 0) {
                delay = 0;
                enterState(LOADER_RUNS);
            } else if (!result) {
                delay = 0;
                enterState(LOADER_OPENS);
            }
            break;
        }
        case LOADER_OPENS:
            navTrace(ndlTrace, s_openDatabases);
            if (loader->openDatabases()) {
                enterState(LOADER_RUNS);
                delay = 0;
            }
            break;
        case LOADER_RUNS: {
            int result = queue->process();
            if (!result)
                delay = 0;
            if (!m_isReady) {
                const int &deadline = getDeadline();
                int time = currentTime();
                if (deadline < time) {
                    traceTiming(startTiming, s_endInit);
                    navTrace(ndlWarningTrace, s_timeout);
                    m_isReady = 1;
                }
                if (result == 1) {
                    int phase;
                    int heading;
                    short chunk[2];
                    int state = getMessageState(1, &phase);
                    if (isEither(lastActiveTime == 0, state == 1) || isEither(state == 2, state == 3) ||
                        (getStartHeading(chunk, &heading) < 0 && chunk[0] == -1)) {
                        lastActiveTime = time;
                    } else if (time - lastActiveTime > 100) {
                        traceTiming(startTiming, s_endInit);
                        m_isReady = 1;
                    }
                } else {
                    lastActiveTime = 0;
                }
            }
            break;
        }
        case LOADER_TESTS:
            navTrace(ndlTrace, s_startTest);
            sleepMilliseconds(100);
            enterState(LOADER_RUNS);
            navTrace(ndlTrace, s_endTest);
            break;
        }
        sleepMilliseconds(delay);
        if (delay < 100)
            delay++;
    }
}
