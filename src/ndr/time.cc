#include <pthread.h>
#include <time.h>
#include <sys/neutrino.h>
#include <sys/syspage.h>

struct CTrace {
    static CTrace *instance() __asm__("FUN_080442f4");
    static void point(int id, int state) __asm__("FUN_080444b8");
    static int log(int level, const char *fmt, ...) __asm__("FUN_0804443c");
};
int debugPrint2(const char *fmt, ...) __asm__("FUN_08044544");

extern struct qtime_entry *gQtime __asm__("d_0809abe4");

unsigned getTime(unsigned div) __asm__("FUN_0804370c");
unsigned getTime(unsigned div)
{
    unsigned long long ns;
    struct qtime_entry *p = gQtime;
    if (p == 0)
        p = gQtime = (struct qtime_entry *)((char *)_syspage_ptr + _syspage_ptr->qtime.entry_off);
    unsigned long long a, b;
    do {
        a = p->nsec;
        b = p->nsec;
    } while (b != a);
    if (p->nsec_inc == 0)
        goto clock;
    if (a == (unsigned long long)-1) {
clock:
        if (ClockTime_r(CLOCK_MONOTONIC, 0, &ns) != 0)
            return 0;
        a = ns;
    }
    return a / div;
}

unsigned getTimeMs() __asm__("FUN_0804379c");
unsigned getTimeMs()
{
    return getTime(1000000);
}

void checkTime(int start, int max, const char *name) __asm__("FUN_080437b8");
void checkTime(int start, int max, const char *name)
{
    int d = getTime(1000000) - start;
    if (d > max) {
        CTrace::instance();
        CTrace::point(1400, 14);
        CTrace::log(5, "timeError %s %ldms/%ld/%d\n", name, d, start, pthread_self());
    }
}

void checkTimeDbg(int start, int max, const char *name) __asm__("FUN_08043840");
void checkTimeDbg(int start, int max, const char *name)
{
    int d = getTime(1000000) - start;
    if (d > max)
        debugPrint2("timeError %s %ldms/%ld\n", name, d, start);
}
