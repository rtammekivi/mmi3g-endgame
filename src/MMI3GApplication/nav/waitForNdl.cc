/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const char s_waitForLoad[] __asm__("s_09425c20");
extern const char s_loadFinished[] __asm__("s_09425c3c");
extern const char s_waitForJob[] __asm__("s_094263f8");
extern const char s_jobReady[] __asm__("s_09426430");
extern const char s_version[] __asm__("s_09426580");

extern const CNavTraceChannel *ndlLoadTrace __asm__("d_09a32a7c");

class CNdlJobQueue {
public:
    bool process() __asm__("FUN_082376d0");
};

class CNdlLoadJob {
public:
    bool isLoading(int id) __asm__("FUN_080b8a38");
    bool wait(int id) __asm__("FUN_08235e98");
    bool waitRecursive(int id) __asm__("FUN_08237ff0");
};

int sleepMilliseconds(int milliseconds) __asm__("FUN_08e880d8");
CNdlJobQueue *getJobQueue() __asm__("FUN_08235f4c");

bool CNdlLoadJob::wait(int id)
{
    navTrace(*ndlLoadTrace, s_waitForLoad);
    while (isLoading(id))
        sleepMilliseconds(100);
    navTrace(*ndlLoadTrace, s_loadFinished);
    return true;
}

bool CNdlLoadJob::waitRecursive(int id)
{
    navTrace(*ndlLoadTrace, s_waitForJob);
    CNdlJobQueue *queue = getJobQueue();
    while (isLoading(id)) {
        if (!queue->process())
            sleepMilliseconds(10);
    }
    navTrace(*ndlLoadTrace, s_jobReady);
    return true;
}

class CCdmLoaderThread {
public:
    void run() __asm__("FUN_08238070");
};

extern CCdmLoaderThread *cdmLoaderThread __asm__("d_09a32a80");

void setupCdmLoader() __asm__("FUN_08237e94");
const char *getCdmLoaderVersion() __asm__("FUN_08238468");
const char *getCdmLoaderDate() __asm__("FUN_0823847c");
void startCdmLoader() __asm__("FUN_082383bc");
void runCdmLoader() __asm__("FUN_082383f0");

void runCdmLoader()
{
    setupCdmLoader();
    const char *version = getCdmLoaderVersion();
    navTrace(ndlTrace, s_version, version, getCdmLoaderDate());
    startCdmLoader();
    while (!cdmLoaderThread)
        sleepMilliseconds(10);
    cdmLoaderThread->run();
}
