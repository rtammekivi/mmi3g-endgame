#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <inttypes.h>
#include <devctl.h>
#include <sys/stat.h>
#include <sys/neutrino.h>
#include <sys/procfs.h>
#include <sys/slog.h>

typedef struct {
    int interval;
    int silent;
    int cachesize;
} cacheinfo_t;

typedef struct {
    int enabled;
    int limit;
    int cycles;
    int count;
    int active;
} check_t;

typedef struct {
    unsigned short mem;
    unsigned char cpu;
} sample_t;

char *hogsopts[] = { "tresh", "cycles", NULL };
char *abortopts[] = { "limit", "cycles", NULL };
char *silentopts[] = { "cachesize", NULL };
char *appName = "MMI3GApplication";
int appPid = -1;

struct {
    procfs_debuginfo info;
    char buff[_POSIX_PATH_MAX];
} map;

void usage(char *name, char *msg)
{
    if (name == NULL)
        name = "checkFreeMem";
    printf("Usage:\n");
    printf("%s [-i check interval in seconds] [-w memory limit in bytes]\n", name);
    printf("additional parameter: [-h for activating hogs - parameter are tresh (treshold in %% CPU), cycles (number of cycles)]\n");
    printf("[-e aborting application if memory falls under limit for n cycles - parameter limit (memory limit), cycles (number of cycles)]\n\n");
    printf("[-s silent mode - don't log information until critical limit is reached\n");
    printf("     parameter: cachesize (nbr of cached values (def 10), printed when critical limit is reached\n");
    printf("%s -i 5 -w 5242880 -h tresh=95,cycles=8 -e limit=2097152,cycles=8 -s cachesize=20\n\n", name);
    if (msg)
        printf("\n         %s\n", msg);
}

char *getProcName(int pid)
{
    char *name = NULL;
    char path[256];
    int fd;

    sprintf(path, "/proc/%d/as", pid);
    if ((fd = open(path, O_RDONLY)) != -1) {
        if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &map, sizeof(map), 0))
            name = NULL;
        else
            name = map.info.path;
        close(fd);
    }
    return name;
}

int findPid(char *procname)
{
    struct dirent *ent;
    DIR *dir;
    int pid = -1;
    char *name = NULL;
    char *base = NULL;
    int found = 0;

    dir = opendir("/proc");
    if (dir == NULL)
        return -1;
    while (!found && (ent = readdir(dir)) != NULL) {
        pid = -1;
        if (isdigit(*ent->d_name)) {
            pid = atoi(ent->d_name);
            name = getProcName(pid);
            if (name && procname) {
                base = strrchr(name, '/');
                if (base)
                    base++;
                else
                    base = name;
                if (strcmp(procname, base) == 0)
                    found = 1;
                else
                    pid = -1;
            }
        }
    }
    closedir(dir);
    return pid;
}

void signalApp(int sig)
{
    if (appPid == -1)
        appPid = findPid(appName);
    if (kill(appPid, sig) == -1 && errno == ESRCH)
        printf("%s (PID %d) has died already", appName, appPid);
}

void dumpCache(cacheinfo_t *ci, sample_t *cache, int pos)
{
    int n = ci->cachesize;
    time_t t = time(NULL);
    struct tm *tm;

    slogf(10000, _SLOG_DEBUG1, "following up to %d cached values (last %d seconds)", ci->cachesize,
          ci->cachesize * ci->interval);
    while (n-- > 0) {
        tm = localtime(&t);
        if (cache[pos].mem) {
            slogf(10000, _SLOG_DEBUG1, "[%d] - %02d:%02d:%02d MEM: %u KB, CPU: %d %%", n + 1, tm->tm_hour,
                  tm->tm_min, tm->tm_sec, cache[pos].mem, cache[pos].cpu);
        } else
            break;
        if (pos == 0)
            pos = ci->cachesize;
        pos--;
        t -= ci->interval;
    }
    memset(cache, 0, ci->cachesize * sizeof(sample_t));
}

int main(int argc, char *argv[])
{
    struct stat st;
    cacheinfo_t ci = { 5, 0, 10 };
    check_t warn = { 0, 0x800000, 8, 0, 0 };
    check_t abrt = { 0, 0x200000, 8, 0, 0 };
    check_t hogs = { 0, 95, 8, 0, 0 };
    sample_t *cache = NULL;
    unsigned pos = 0;
    int mark = 0;
    int idleId = ClockId(1, 1);
    uint64_t start, idleStart, end, idleEnd;
    int load;
    char *subopts;
    char *value;
    int errors = 0;
    int opt;
    int n;

    if (argc < 3) {
        usage(argv[0], NULL);
        if (stat("/proc", &st) == 0)
            printf("Current free memory: %u KB\n", st.st_size / 1024);
        return 0;
    }

    while ((opt = getopt(argc, argv, "i:w:h:e:s:v")) != -1) {
        switch (opt) {
        case 'i':
            ci.interval = strtol(optarg, NULL, 10);
            if (ci.interval == 0) {
                errors++;
                usage(NULL, "-i: specify sleep intervall\n");
            }
            break;
        case 'w':
            warn.enabled = 1;
            warn.limit = strtol(optarg, NULL, 10);
            if (warn.limit == 0) {
                errors++;
                usage(NULL, "-w: specify memory limit in bytes\n");
            }
            break;
        case 'h':
            hogs.enabled = 1;
            subopts = optarg;
            while (*subopts != '\0') {
                switch (getsubopt(&subopts, hogsopts, &value)) {
                case 0:
                    if (value == NULL) {
                        errors++;
                        usage(NULL, "-h missing parameter 'tresh='");
                    } else
                        hogs.limit = strtol(value, NULL, 10);
                    break;
                case 1:
                    if (value == NULL) {
                        errors++;
                        usage(NULL, "-h missing parameter 'cycles='");
                    } else
                        hogs.cycles = strtol(value, NULL, 10);
                    break;
                }
            }
            break;
        case 'e':
            abrt.enabled = 1;
            subopts = optarg;
            while (*subopts != '\0') {
                switch (getsubopt(&subopts, abortopts, &value)) {
                case 0:
                    if (value == NULL) {
                        errors++;
                        printf("-e missing parameter 'limit='");
                    } else
                        abrt.limit = strtol(value, NULL, 10);
                    break;
                case 1:
                    if (value == NULL) {
                        errors++;
                        printf("-h missing parameter 'cycles='");
                    } else
                        abrt.cycles = strtol(value, NULL, 10);
                    break;
                }
            }
            break;
        case 's':
            ci.silent = 1;
            subopts = optarg;
            while (*subopts != '\0') {
                switch (getsubopt(&subopts, silentopts, &value)) {
                case 0:
                    n = strtol(value, NULL, 10);
                    if (n > 10)
                        ci.cachesize = n;
                    break;
                }
            }
            break;
        case '?':
            errors++;
            usage(NULL, NULL);
            break;
        default:
            errors++;
            usage(NULL, NULL);
            break;
        }
        if (errors > 0)
            return -1;
    }

    if (ci.silent) {
        cache = malloc(ci.cachesize * sizeof(sample_t));
        memset(cache, 0, ci.cachesize * sizeof(sample_t));
    }
    pos = -1;

    while (1) {
        ClockTime(CLOCK_MONOTONIC, NULL, &start);
        ClockTime(idleId, NULL, &idleStart);
        sleep(ci.interval);
        ClockTime(CLOCK_MONOTONIC, NULL, &end);
        ClockTime(idleId, NULL, &idleEnd);
        load = ((end - start) - (idleEnd - idleStart)) * 100 / (end - start);

        if (stat("/proc", &st) == 0) {
            if (warn.enabled && st.st_size < warn.limit && st.st_size >= abrt.limit && warn.active == 0) {
                warn.active = 1;
                printf("%s detected low memory conditions: free mem is %u KB\n", argv[0], st.st_size / 1024);
                slogf(10000, _SLOG_DEBUG1, "%s detected low memory conditions: free mem is %u KB\n", argv[0],
                      st.st_size / 1024);
                if (ci.silent)
                    dumpCache(&ci, cache, pos);
                fflush(stdout);
                system("showmem -P");
                signalApp(SIGHUP);
                sleep(5);
                printf("%s end of memory usage dump\n", argv[0]);
            }
            if (abrt.enabled && st.st_size < abrt.limit && ++abrt.count == abrt.cycles) {
                printf("%s detected CRITICAL low memory conditions: free mem is %u KB, below %d for %d sec\n",
                       argv[0], st.st_size / 1024, abrt.limit / 1024, abrt.cycles * ci.interval);
                slogf(10000, _SLOG_DEBUG1,
                      "%s detected CRITICAL low memory conditions: free mem is %u KB, below %d for %d sec\n",
                      argv[0], st.st_size / 1024, abrt.limit / 1024, abrt.cycles * ci.interval);
                fflush(stdout);
                if (ci.silent)
                    dumpCache(&ci, cache, pos);
                signalApp(SIGHUP);
                sleep(5);
                printf("%s end of memory usage dump\n", argv[0]);
                printf("%s sending SIGABRT to MMI3GApplication (PID %d)\n", argv[0], appPid);
                fflush(stdout);
                slogf(10000, _SLOG_DEBUG1, "%s sending SIGABRT to MMI3GApplication (PID %d)\n", argv[0], appPid);
                signalApp(SIGABRT);
                printf("%s waiting 5 seconds, then calling showmem\n", argv[0]);
                sleep(5);
                system("pidin in");
                system("showmem -P");
                system("ls -lh /tmp");
            }
        }

        if (!ci.silent) {
            slogf(10000, _SLOG_DEBUG1, "MEM: %u KB, CPU: %d %%", st.st_size / 1024, load);
        } else {
            pos++;
            pos %= ci.cachesize;
            cache[pos].mem = st.st_size / 1024;
            cache[pos].cpu = load;
        }

        if (hogs.enabled) {
            if (load >= hogs.limit) {
                if (++hogs.count >= hogs.cycles) {
                    hogs.count = 0;
                    if (hogs.active == 0) {
                        mark++;
                        hogs.active = 1;
                        printf("%s: CPU-load at %d%% and above %d%% during %d cycles - starting hbhogs (mark %d)",
                               argv[0], load, hogs.limit, hogs.cycles, mark);
                        slogf(10000, _SLOG_DEBUG1,
                              "%s: CPU-load at %d%% and above %d%% during %d cycles - starting hbhogs (mark %d)",
                              argv[0], load, hogs.limit, hogs.cycles, mark);
                        if (ci.silent)
                            dumpCache(&ci, cache, pos);
                        fflush(stdout);
                        system("/usr/bin/hbhogs");
                    }
                }
            } else {
                hogs.count = 0;
                hogs.active = 0;
            }
        }
    }
    free(cache);
    return 0;
}
