#include "qnx.h"

#ifdef __USAGE
measures the cpu load per pid/thread and displays the top threads

parameters are
-t length of sampling intervall in ms (defaults to 3000)
-n number of threads to show (defaults to 10)
-c enables cyclic mode
-p priority to run at 
-e estimated nbr of threads - this speeds up thread collection
#endif

const int NAME_LEN = 255;
const int KEY_OFFSET = 4;
const char PROC[] = "/proc";
const int SETTLE_MS = 20;

struct thread {
    int pid;
    int clockid;
    _Uint64t time;
    unsigned short tid;
    float load;
};

struct options {
    unsigned int interval;
    unsigned short count;
    unsigned short prio;
    int cyclic;
    unsigned int est;
};

options opts;
_Uint64t start;
procfs_debuginfo map;
DIR *dir;

void parse_args(int argc, char *argv[], unsigned int *interval, unsigned short *count, unsigned short *prio,
                int *cyclic, unsigned int est)
{
    int c;

    *interval = 3000;
    *count = 10;
    *prio = 0;
    *cyclic = 0;
    est = 0;
    while ((c = getopt(argc, argv, "t:n:cp:e:")) != -1) {
        switch (c) {
        case 't':
            *interval = strtol(optarg, NULL, 10);
            if (*interval < 1000) {
                printf("-t: length of sampling intervall in ms. Must be >1000.\n");
                exit(-1);
            }
            break;
        case 'n':
            *count = strtol(optarg, NULL, 10);
            if (*count == 0) {
                printf("-n: number of threads to show, default is 10.\n");
                exit(-1);
            }
            break;
        case 'c':
            *cyclic = 1;
            break;
        case 'p':
            *prio = strtol(optarg, NULL, 10);
            if (*prio > 65) {
                printf("-p: priority to run this tool. Must be < 65.\n");
                exit(-1);
            }
            break;
        case 'e':
            est = strtol(optarg, NULL, 10);
            if (est > 1000) {
                printf("-e: estimated number of threads. Must be < 1000. If not given, the tool does a "
                       "count-increases cpu usage.\n");
                exit(-1);
            }
            break;
        }
    }
}

int count_threads()
{
    struct dirent *ent = NULL;
    int fd = -1;
    char path[512];
    int total = 0;
    int pid;
    procfs_info *info = NULL;

    dir = opendir(PROC);
    rewinddir(dir);
    while ((ent = readdir(dir)) != NULL) {
        if ((pid = atoi(ent->d_name)) != 0) {
            strcat(strcat(strcat(strcpy(path, PROC), "/"), ent->d_name), "/as");
            fd = open(path, O_RDONLY);
            if (fd == -1) {
                closedir(dir);
                return -1;
            }
            info = (procfs_info *)path;
            if (devctl(fd, DCMD_PROC_INFO, info, 512, NULL))
                break;
            total += info->num_threads;
            close(fd);
        }
    }
    close(fd);
    closedir(dir);
    return total;
}

int collect(thread *t, int max);
void compute(thread *t, int n);
int compare(const void *a, const void *b);

int sample(thread *t, int max)
{
    int n;

    n = collect(t, max);
    delay(opts.interval);
    compute(t, n);
    qsort(t, n, sizeof(thread), compare);
    return n;
}

int collect(thread *t, int max)
{
    DIR *dir = NULL;
    struct dirent *ent = NULL;
    int pid;
    int tid;
    int cid;
    int n = 0;
    int i;
    _Uint64t time;
    int ret;

    dir = opendir(PROC);
    if (dir != NULL) {
        ent = readdir(dir);
        while (ent != NULL) {
            pid = atoi(ent->d_name);
            if (pid > 0) {
                tid = 1;
                while ((cid = ClockId(pid, tid)) != -1 && n < max) {
                    t[n].pid = pid;
                    t[n].tid = tid++;
                    t[n].clockid = cid;
                    t[n].load = 0;
                    n++;
                }
            }
            ent = readdir(dir);
        }
        delay(SETTLE_MS);
        ClockTime(CLOCK_MONOTONIC, NULL, &start);
        for (i = 0; i < n; i++) {
            time = 0;
            ret = ClockTime(t[i].clockid, NULL, &time);
            if (ret != -1)
                t[i].time = time;
        }
        closedir(dir);
    }
    return n;
}

void compute(thread *t, int n)
{
    _Uint64t now;
    _Uint64t total;
    int i;
    _Uint64t time;
    int ret;
    _Uint64t diff;
    float load;

    if (n > 0) {
        now = 0;
        ClockTime(CLOCK_MONOTONIC, NULL, &now);
        total = now - start;
        for (i = 0; i < n; i++) {
            time = t[i].time;
            ret = ClockTime(t[i].clockid, NULL, &time);
            if (ret != -1) {
                diff = time - t[i].time;
                load = (float)diff * 100.0 / (float)total;
                t[i].load = load <= 100.0f ? load : 0.0f;
            }
        }
        delay(SETTLE_MS);
    }
}

const char *get_name(int pid, int tid, char *name, int *prio, char *state)
{
    const char *ret = "";
    char path[256];
    int fd;
    procfs_status status;
    struct thread_local_storage tls;
    int found;
    const char *p;

    *name = '\0';
    found = 0;
    if (pid == 1) {
        if (tid == 1)
            strcpy(name, "Idle");
        *prio = 0;
        *state = ' ';
        return "procnto";
    }
    sprintf(path, "%s/%d/as", PROC, pid);
    if ((fd = open(path, O_RDONLY)) != -1) {
        if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &map, sizeof(map), NULL) == 0) {
            p = rindex(map.path, '/');
            if (p)
                ret = ++p;
            else
                ret = map.path;
            status.tid = tid;
            if (devctl(fd, DCMD_PROC_TIDSTATUS, &status, sizeof(status), NULL) == 0) {
                if (status.tid == tid) {
                    if (status.state) {
                        lseek(fd, status.tls, SEEK_SET);
                        read(fd, &tls, sizeof(tls));
                        if (tls.numkeys) {
                            void *keys = malloc(tls.numkeys * sizeof(int));
                            int i;
                            int n;
                            int j;

                            lseek(fd, (off_t)tls.keydata, SEEK_SET);
                            read(fd, keys, tls.numkeys * sizeof(int));
                            for (i = 0; i < tls.numkeys; i++) {
                                lseek(fd, ((int *)keys)[i] + KEY_OFFSET, SEEK_SET);
                                n = read(fd, name, NAME_LEN);
                                for (j = 0; j < n; j++) {
                                    if (!isprint(name[j]) && name[j])
                                        name[j] = '\0';
                                }
                                name[strlen(name)] = '\0';
                                found = 1;
                                break;
                            }
                            free(keys);
                        }
                    }
                    *prio = status.priority;
                    switch (status.policy) {
                    case 1:
                        *state = 'f';
                        break;
                    case 2:
                        *state = 'r';
                        break;
                    case 4:
                        *state = 's';
                        break;
                    default:
                        *state = '?';
                        break;
                    }
                }
                if (!found)
                    *name = '\0';
            }
        }
        close(fd);
    }
    return ret;
}

void set_prio(int prio)
{
    struct sched_param param;

    param.sched_priority = prio;
    SchedSet(0, 0, SCHED_NOCHANGE, &param);
}

int compare(const void *a, const void *b)
{
    int ret = 0;
    const thread *ta = (const thread *)a;
    const thread *tb = (const thread *)b;

    if (ta->load > tb->load)
        ret = -1;
    else if (ta->load < tb->load)
        ret = 1;
    return ret;
}

int main(int argc, char *argv[])
{
    int ret;
    const char *name = NULL;
    char buf[256];
    int prio;
    char state;
    int mark = 0;

    parse_args(argc, argv, &opts.interval, &opts.count, &opts.prio, &opts.cyclic, opts.est);
    if (opts.prio)
        set_prio(opts.prio);
    int n = opts.est ? opts.est : count_threads() + 10;
    thread t[n];
    int found;
    int i;
    do {
        memset(t, 0, n * sizeof(thread));
        found = sample(t, n);
        if (opts.cyclic)
            printf("Cyclic hogs - mark %d\n", ++mark);
        printf("Load      Pid   Tid Prio Name\n");
        for (i = 0; i < opts.count; i++) {
            name = get_name(t[i].pid, t[i].tid, buf, &prio, &state);
            printf("%4.1f%%  %6u  %4u %2u%c %s %s\n", t[i].load, t[i].pid, t[i].tid, prio, state, name, buf);
        }
    } while (opts.cyclic);
    return 0;
}
