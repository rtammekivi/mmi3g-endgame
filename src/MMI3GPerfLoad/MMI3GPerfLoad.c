#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <inttypes.h>
#include <alloca.h>
#include <pthread.h>
#include <sched.h>
#include <devctl.h>
#include <sys/stat.h>
#include <sys/neutrino.h>
#include <sys/procfs.h>
#include <sys/syspage.h>
#include <sys/slog.h>

int useSlog = 0;

int logmsg(const char *fmt, ...)
{
    int ret = 0;
    va_list ap;

    va_start(ap, fmt);
    printf("### ");
    vprintf(fmt, ap);
    printf(" ###\n");
    if (useSlog)
        ret = vslogf(0xa0271a, _SLOG_ERROR, fmt, ap);
    va_end(ap);
    return ret;
}

void usage(FILE *fp)
{
    fprintf(fp, "USAGE:\n");
    fprintf(fp, "MMI3GPerfLoad [-q] [-d <delay>] [-l <limit-for-print>] [-t] [-p]\n");
    fprintf(fp, "  -q                   quiet, if not given, ramguard will print every time minFree is changed\n");
    fprintf(fp, "  -d delay             delay time between checks (in millisec, default 1000)\n");
    fprintf(fp, "  -l limit-for-print   ramguard gets active below this limit (in kB)\n");
    fprintf(fp, "  -s                   write in SysLogger\n");
    fprintf(fp, "  -S                   do not write in SysLogger\n");
    fprintf(fp, "  -t                   show timestamps\n");
    fprintf(fp, "  -T                   hide timestamps\n");
    fprintf(fp, "  -m                   memory probe mode (eat memory until nothing is left)\n");
    fprintf(fp, "  -p priority          the qnx priority to use\n");
}

int getTimeMs(void)
{
    struct timespec ts;
    uint64_t ns;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    ns = (uint64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
    return ns / 1000000;
}

int getFreeMem(void)
{
    char path[50];
    int fd;
    int size;
    struct stat st;
    procfs_sysinfo *sysinfo;
    int freeMem;
    int totalMem;

    sprintf(path, "/proc");
    if ((fd = open(path, O_RDONLY)) == -1) {
        fprintf(stderr, "MMI3GPerfLoad: couldn't open %s: %s\n", path, strerror(errno));
        return -1;
    }
    sysinfo = (procfs_sysinfo *)path;
    if (devctl(fd, DCMD_PROC_SYSINFO, sysinfo, sizeof(path), 0) != EOK) {
        fprintf(stderr, "MMI3GPerfLoad: couldn't get info for %s: %s\n", path, strerror(errno));
        return -1;
    }
    size = sysinfo->total_size;
    sysinfo = alloca(size);
    if (sysinfo == NULL) {
        fprintf(stderr, "MMI3GPerfLoad: couldn't get memory for %s: %s\n", path, strerror(errno));
        return -1;
    }
    if (devctl(fd, DCMD_PROC_SYSINFO, sysinfo, size, 0) != EOK) {
        fprintf(stderr, "MMI3GPerfLoad: couldn't get info for %s: %s\n", path, strerror(errno));
        return -1;
    }
    if (fstat(fd, &st) == -1) {
        fprintf(stderr, "MMI3GPerfLoad: couldn't get stat info for %s: %s\n", path, strerror(errno));
        return -1;
    }
    freeMem = st.st_size;
    totalMem = _SYSPAGE_ENTRY(sysinfo, system_private)->ramsize;
    close(fd);
    return freeMem;
}

int main(int argc, char *argv[])
{
    int delayMs = 1000;
    int limit = -1;
    int cpuLimit = 100;
    int prio = -1;
    int quiet = 0;
    int probe = 0;
    int timestamps = 1;
    int freeMem;
    int done;
    char *mem = NULL;
    int idleId = ClockId(1, 1);
    uint64_t idleStart = 0;
    uint64_t idleEnd = 0;
    uint64_t start = 0;
    uint64_t end = 0;
    float cpuLoad = 0.0;
    int policy = 0;
    struct sched_param param;
    char *optstring = "hc:d:l:qstmp:";
    char opt;
    int minFree;
    int print;

    while ((opt = getopt(argc, argv, optstring)) != -1) {
        switch (opt) {
        case 'q':
            quiet = 1;
            break;
        case 'd':
            delayMs = strtoul(optarg, NULL, 0);
            break;
        case 'l':
            limit = strtoul(optarg, NULL, 0);
            break;
        case 'c':
            cpuLimit = strtoul(optarg, NULL, 0);
            break;
        case 's':
            useSlog = 1;
            break;
        case 'S':
            useSlog = 0;
            break;
        case 't':
            timestamps = 1;
            break;
        case 'T':
            timestamps = 0;
            break;
        case 'm':
            probe = 1;
            break;
        case 'p':
            prio = strtoul(optarg, NULL, 0);
            break;
        case 'h':
            usage(stdout);
            return 0;
            break;
        default:
            usage(stdout);
            return 0;
            break;
        }
    }

    if (prio != -1) {
        pthread_getschedparam(pthread_self(), &policy, &param);
        if (prio <= sched_get_priority_max(policy) && prio >= sched_get_priority_min(policy)) {
            param.sched_priority = prio;
            pthread_setschedparam(pthread_self(), policy, &param);
        } else
            printf("MMI3GPerfLoad: priority out of range!\n");
    }

    if (probe) {
        printf("MMI3GPerfLoad: probe mode.\n");
        freeMem = getFreeMem();
        done = 0;
        while (!done) {
            minFree = freeMem / 10;
            printf("MMI3GPerfLoad: freeMem is %10d, probing %9d ... ", freeMem, minFree);
            mem = (char *)malloc(minFree);
            if (mem)
                printf("ok\n");
            else {
                printf("couldn't get memory!\n");
                done = 1;
            }
            freeMem = getFreeMem();
        }
        printf("MMI3GPerfLoad: probing over, freeMem is %10d.\n", freeMem);
    } else {
        minFree = getFreeMem() / 1024;
        print = 1;
        while (1) {
            freeMem = getFreeMem() / 1024;
            if (freeMem < 0) {
                printf("MMI3GPerfLoad: aborted due to previous error.\n");
                return 1;
            }
            if (freeMem < minFree) {
                minFree = freeMem;
                if (!quiet)
                    print = 1;
            }
            cpuLoad = (float)((end - start) - (idleEnd - idleStart)) * 100.0 / (end - start);
            if (cpuLoad > cpuLimit && !quiet)
                print = 1;
            if (print || limit < 0 || freeMem < limit) {
                if (timestamps)
                    logmsg("MMI3GPerfLoad: t=%9d [msec] %7d free [kB], %7d min [kB], %6.2f%% CPU Load", getTimeMs(),
                           freeMem, minFree, cpuLoad);
                else
                    logmsg("MMI3GPerfLoad: %7d free [kB], %7d min [kB], %6.2f%% CPU Load", freeMem, minFree, cpuLoad);
                fflush(stdout);
            }
            print = 0;
            ClockTime(idleId, NULL, &idleStart);
            ClockTime(CLOCK_MONOTONIC, NULL, &start);
            delay(delayMs);
            ClockTime(idleId, NULL, &idleEnd);
            ClockTime(CLOCK_MONOTONIC, NULL, &end);
        }
    }
    return 0;
}
