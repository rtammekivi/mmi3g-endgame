/* asmtree-syms: main=0x080432c0 */
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sched.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>

extern "C" int pathmgr_symlink(const char *, const char *);

void setLevel(char module, int level) __asm__("FUN_0806eed0");
int getTimeMs() __asm__("FUN_0804379c");
void debugInfo(const char *fmt, ...) __asm__("FUN_0804462c");
void traceInit() __asm__("FUN_080446b8");

struct CTrace {
    static CTrace *instance() __asm__("FUN_080442f4");
    static void point(int id, int state) __asm__("FUN_080444b8");
    static int log(int level, const char *fmt, ...) __asm__("FUN_0804443c");
};

struct CThreadA {
    static CThreadA *instance() __asm__("FUN_08049ea8");
    void start() __asm__("FUN_0804af5c");
};
void stopThread(CThreadA *) __asm__("FUN_0804af84");
struct CCmdLine {
    static CCmdLine *instance() __asm__("FUN_0804aff4");
    void parse(int argc, char **argv) __asm__("FUN_0804b078");
};
struct CResMgr {
    static dispatch_t *dispatch() __asm__("FUN_08083a4c");
};
int resmgrDetach(dispatch_t *, int) __asm__("FUN_080824ac");
int resmgrStop(dispatch_t *, int) __asm__("FUN_08082460");
int resmgrInit(dispatch_t *, int) __asm__("FUN_08083690");
dispatch_context_t *resmgrStart(dispatch_t *) __asm__("FUN_0808235c");
dispatch_context_t *resmgrLoop(dispatch_t *, dispatch_context_t *) __asm__("FUN_080823c4");

extern int gLogToConsole __asm__("d_080994cc");
extern int gPropertyDumpSelection __asm__("d_080994d0");
extern int gCreateLink __asm__("d_0809956c");
extern volatile int loopCount __asm__("d_08099490");
extern int signals[] __asm__("d_08099494");

static int done = 0;

void cleanup() __asm__("FUN_080430dc");
void cleanup()
{
    if (done == 1)
        return;
    done = 1;
    stopThread(CThreadA::instance());
    dispatch_t *dpp = CResMgr::dispatch();
    if (resmgrDetach(dpp, 0) == -1) {
        CTrace::instance();
        CTrace::point(1400, 12);
        CTrace::log(2, "Unable to detach device %s", 0);
    }
    resmgrStop(dpp, 0);
    CTrace::instance();
    CTrace::point(1400, 1);
    CTrace::log(5, "process terminated PID=%x", getpid());
}

void sigHandler(int sig) __asm__("FUN_08043194");
void sigHandler(int sig)
{
    CTrace::instance();
    CTrace::point(1400, 9);
    CTrace::log(5, "Signal %d received", sig);
    switch (sig) {
    case SIGINT:
    case SIGABRT:
    case SIGTERM:
        cleanup();
        _exit(0);
    case SIGALRM:
        cleanup();
        _exit(1);
    }
}

void logArgs(int argc, char **argv) __asm__("FUN_08043210");
void logArgs(int argc, char **argv)
{
    char buf[256];
    char *p = buf;
    int left = sizeof(buf);
    buf[0] = 0;
    for (int i = 1; i < argc; i++) {
        if (left != sizeof(buf)) {
            strcat(p, " ");
            p++;
            left--;
        }
        int len = strlen(argv[i]);
        if (left <= 0)
            break;
        strncpy(p, argv[i], left);
        left -= len;
        p += len;
        if (left < 0)
            break;
    }
    buf[255] = 0;
    CTrace::instance();
    CTrace::log(5, "cmdline args: %s", buf);
}

int main(int argc, char **argv)
{
    setLevel(50, 0);
    setLevel(97, 0);
    setLevel(114, 3);
    CTrace::instance();
    CTrace::point(1400, 0);
    CTrace::log(5, "process started PID=%x on %d", getpid(), getTimeMs());
    logArgs(argc, argv);
    CCmdLine::instance()->parse(argc, argv);
    if (gLogToConsole)
        traceInit();
    debugInfo("CCmdLineOpt::mPropertyDumpSelection = %08x\n", gPropertyDumpSelection);
    debugInfo("CCmdLineOpt::getLogToConsole = %s\n", gLogToConsole ? "true" : "false");
    if (gCreateLink == 0) goto skip;
    if (pathmgr_symlink("/dev/ndr/name", "/dev/navi") != 0 && errno != EBUSY)
        CTrace::log(5, "No Proc link from %s to %s (%s)\n", "/dev/ndr/name", "/dev/navi", strerror(errno));
skip:
    for (;;) {
        int i;
        for (i = 0; signals[i]; i++)
            signal(signals[i], SIG_IGN);
        for (i = 0; signals[i]; i++)
            signal(signals[i], sigHandler);
        dispatch_t *dpp = CResMgr::dispatch();
        int r = resmgrInit(dpp, 0);
        if (r == -1) {
            CTrace::point(1400, 10);
            CTrace::log(2, "Unable to allocate dispatch handle");
            break;
        }
        if (r == -2) {
            CTrace::point(1400, 11);
            CTrace::log(2, "Unable to attach name to %s", 0);
            break;
        }
        struct sched_param param;
        param.sched_priority = 10;
        sched_setparam(0, &param);
        SchedSet(0, 0, SCHED_RR, &param);
        CThreadA::instance()->start();
        dispatch_context_t *ctp = resmgrStart(dpp);
        if (ctp == 0)
            break;
        do {
            ctp = resmgrLoop(dpp, ctp);
            loopCount++;
        } while (ctp);
    }
    CTrace::point(1400, 1);
    CTrace::log(5, "process terminated PID=%x", getpid());
    return 0;
}
