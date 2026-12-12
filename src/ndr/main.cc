#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/dispatch.h>

struct CTrace {
    static CTrace *instance() __asm__("FUN_080442f4");
    static void point(int id, int state) __asm__("FUN_080444b8");
    static int log(int level, const char *fmt, ...) __asm__("FUN_0804443c");
};

struct CThreadA {
    static CThreadA *instance() __asm__("FUN_08049ea8");
};
void stopThread(CThreadA *) __asm__("FUN_0804af84");
struct CResMgr {
    static dispatch_t *dispatch() __asm__("FUN_08083a4c");
};
int resmgrDetach(dispatch_t *, int) __asm__("FUN_080824ac");
int resmgrStop(dispatch_t *, int) __asm__("FUN_08082460");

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
