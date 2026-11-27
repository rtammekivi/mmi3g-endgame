#include "ipc-test.h"

#ifdef __USAGE
%C [options] script

Options:
 -c number Channel number
 -n name   Device name (e.g. 'ipc')
 -r        Read mode
 -w        Write mode
 -b        Blocks if there are no buffers for reading or writting
 -p prio   Change the priority of the given channel
 -o 0..1   Enables (1) or disables (0) the whole IPC communication
 -d delay  Delay in ms before exit
 -v        Verbose (in write mode you'll get a command prompt)

 script    Script filename (only executed if no options are given)
#endif

struct config cfg;

static int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGSEGV, SIGBUS, SIGABRT, 0 };
static int fd = -1;

static struct {
    unsigned int rx;
    unsigned int most;
    unsigned int rx_errors;
    unsigned int tx;
    unsigned int tx_errors;
} stats;

static int open_channel(void);
static int set_priority(int fd);
static int driver_onoff(void);
static void sig_handler(int sig);
static void reset_stats(void);
static void print_stats(void);

int main(int argc, char *argv[])
{
    struct timespec start;
    struct timespec now;
    int i;
    int n;

    clock_gettime(CLOCK_REALTIME, &start);
    for (i = 0; signals[i]; i++)
        signal(signals[i], SIG_IGN);
    for (i = 0; signals[i]; i++)
        signal(signals[i], sig_handler);
    reset_stats();
    init_channels();
    init_cfg();
    parse_args(argc, argv);
    if (cfg.onoff != -1 && !driver_onoff())
        exit(1);
    if (cfg.mode != -1) {
        fd = open_channel();
        set_priority(fd);
        if (cfg.mode & O_WRONLY) {
            unsigned int count = 0;
            char cmd = 'e';
            int done = 0;

            while (!done) {
                if (cfg.interval == 0 && cfg.count == 0) {
                    printf("\rWait for command - ");
                    cmd = getchar();
                } else if (cfg.count > count) {
                    cmd = 'w';
                } else if (cfg.count <= count) {
                    cmd = 'e';
                }
                switch (cmd) {
                case 'w':
                    n = write(fd, cfg.data, cfg.length);
                    if (n == -1) {
                        if (errno != ENOMEM) {
                            stats.tx_errors++;
                            if (cfg.verbose)
                                printf("   Error in writting (%d, %s)\n", errno, strerror(errno));
                        }
                    } else {
                        count++;
                        stats.tx++;
                        if (cfg.verbose)
                            printf("   %d bytes written\n", n);
                    }
                    if (cfg.interval)
                        usleep(cfg.interval * 1000);
                    break;
                case 'e':
                    print_stats();
                    done = 1;
                    break;
                case '?':
                    if (cfg.verbose)
                        printf("Commands:\n");
                    if (cfg.verbose)
                        printf("   w - write a message\n");
                    if (cfg.verbose)
                        printf("   e - exit\n");
                    if (cfg.verbose)
                        printf("   ? - shows this menu\n");
                    break;
                }
            }
        } else {
            for (;;) {
                int j;

                n = read(fd, cfg.data, cfg.length);
                if (n != -1) {
                    if (cfg.verbose) {
                        clock_gettime(CLOCK_REALTIME, &now);
                        if (cfg.verbose)
                            printf("%08u: %d bytes received",
                                   (now.tv_sec - start.tv_sec) * 1000 + (now.tv_nsec - start.tv_nsec) / 1000000, n);
                        for (j = 0; j < n; j++) {
                            if ((j & 15) == 0 && cfg.verbose)
                                printf("\n   ");
                            if (cfg.verbose)
                                printf("%02X ", cfg.data[j]);
                        }
                        if (cfg.verbose)
                            printf("\n");
                    }
                    for (i = 0; i < n; i++) {
                        if (cfg.data[i] == 0xfa && cfg.data[i + 1] == 0xde)
                            stats.most++;
                    }
                    stats.rx++;
                } else {
                    if (cfg.verbose)
                        printf("Error (%d, %s) in receiving data\n", errno, strerror(errno));
                    stats.rx_errors++;
                }
            }
        }
        if (cfg.delay)
            usleep(cfg.delay * 1000);
        close(fd);
    }
    exit(0);
}

static int open_channel(void)
{
    int fd;
    char path[32];

    sprintf(path, "/dev/%s/ch%u", cfg.name, cfg.channel);
    fd = open(path, cfg.mode);
    if (fd == -1) {
        printf("Unable to open channel %u\n", cfg.channel);
        exit(1);
    }
    if (cfg.mode == O_RDWR) {
        if (cfg.verbose)
            printf("Channel '%s' opened (Read/Write)\n", path);
    } else if (cfg.mode == O_RDONLY) {
        if (cfg.verbose)
            printf("Channel '%s' opened (Read only)\n", path);
    } else if (cfg.mode == O_WRONLY) {
        if (cfg.verbose)
            printf("Channel '%s' opened (Write only)\n", path);
    }
    return fd;
}

static int set_priority(int fd)
{
    unsigned char prio;

    if (devctl(fd, DCMD_IPC_GET_PRIORITY, &prio, 1, NULL) == 0) {
        if (cfg.prio != prio) {
            if (devctl(fd, DCMD_IPC_SET_PRIORITY, &cfg.prio, 1, NULL) == 0) {
                if (cfg.verbose)
                    printf("Priority set to %d\n", cfg.prio);
            } else {
                printf("Can't set priorityto %d\n", cfg.prio);
                return 0;
            }
        }
    } else {
        printf("Can't set priorityto %d\n", cfg.prio);
        return 0;
    }
    return 1;
}

static int driver_onoff(void)
{
    char path[52];
    int fd;
    int ret = 0;

    sprintf(path, "/dev/%s/onoff", cfg.name);
    fd = open(path, O_RDONLY);
    if (fd == -1) {
        printf("Can't start driver '%s'", path);
    } else {
        if (cfg.onoff == 1) {
            if (devctl(fd, DCMD_IPC_ON, NULL, 0, NULL)) {
                printf("Can't start driver '%s'", path);
            } else {
                if (cfg.verbose)
                    printf("Driver '%s' switched on\n", path);
                ret = 1;
            }
        } else {
            if (devctl(fd, DCMD_IPC_OFF, NULL, 0, NULL)) {
                printf("Can't stop driver '%s'", path);
            } else {
                if (cfg.verbose)
                    printf("Driver '%s' switched off\n", path);
                ret = 1;
            }
        }
        close(fd);
    }
    return ret;
}

static void sig_handler(int sig)
{
    static char *name;

    switch (sig) {
    case SIGTERM:
        name = "SIGTERM";
        break;
    case SIGINT:
        name = "SIGINT";
        break;
    case SIGHUP:
        name = "SIGHUP";
        break;
    case SIGALRM:
        name = "SIGALRM";
        break;
    case SIGSEGV:
        name = "SIGSEGV";
        break;
    case SIGBUS:
        name = "SIGBUS";
        break;
    case SIGABRT:
        name = "SIGABRT";
        break;
    default:
        name = "?";
        break;
    }
    printf("Got hit with signal %d (%s)\n", sig, name);
    if (sig == SIGSEGV || sig == SIGBUS) {
        signal(sig, SIG_DFL);
    } else if (sig == SIGALRM) {
        if (fd != -1)
            close(fd);
        exit(1);
    } else {
        if (!close_all()) {
            print_stats();
            if (fd != -1)
                close(fd);
        }
        exit(0);
    }
}

static void reset_stats(void)
{
    stats.rx = 0;
    stats.most = 0;
    stats.rx_errors = 0;
    stats.tx = 0;
    stats.tx_errors = 0;
}

static void print_stats(void)
{
    printf("\nStatistics\n");
    printf("   %u messages received\n", stats.rx);
    printf("   %u MOST messages received\n", stats.most);
    printf("   %u errors received\n", stats.rx_errors);
    printf("   %u messages transmitted\n", stats.tx);
    printf("   %u errors in transmission\n", stats.tx_errors);
}
