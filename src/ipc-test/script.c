#include "ipc-test.h"

#define MAX_CHANNELS 10

struct channel {
    int fd;
    char name[100];
    unsigned char prio;
    int mode;
    int reserved;
    unsigned int rx_timeout;
    unsigned int rx_count;
    pthread_t *rx_thread;
    unsigned int tx_interval;
    unsigned int tx_count;
    unsigned char data[256];
    unsigned int tx_length;
    pthread_t *tx_thread;
    unsigned int rx;
    unsigned int most;
    unsigned int rx_errors;
    unsigned int tx;
    unsigned int tx_errors;
};

static struct channel channels[MAX_CHANNELS];

static void execute(char *cmd, char *args);
static void *rx_thread(void *arg);
static void *tx_thread(void *arg);
static void process_line(char *line);
static pthread_t *create_thread(void *(*func)(void *), void *arg, int prio);
static void join_thread(pthread_t *thread);

void init_channels(void)
{
    unsigned int i;

    for (i = 0; i < MAX_CHANNELS; i++) {
        channels[i].fd = -1;
        channels[i].rx_thread = NULL;
        channels[i].tx_thread = NULL;
    }
}

void run_script(char *file)
{
    static char line[1024];
    FILE *fp;

    if (file || !*file) {
        if (cfg.verbose)
            printf("Script file '%s'\n", file);
        fp = fopen(file, "r");
        if (fp) {
            while (fgets(line, sizeof(line), fp))
                process_line(line);
            fclose(fp);
        } else if (cfg.verbose) {
            printf("   File not found\n");
        }
    }
}

int close_all(void)
{
    unsigned int i;
    int ret = 0;

    for (i = 0; i < MAX_CHANNELS; i++) {
        if (channels[i].rx_thread) {
            join_thread(channels[i].rx_thread);
            free(channels[i].rx_thread);
            ret = 1;
        }
        if (channels[i].tx_thread) {
            join_thread(channels[i].tx_thread);
            free(channels[i].tx_thread);
            ret = 1;
        }
        if (channels[i].fd != -1) {
            close(channels[i].fd);
            ret = 1;
        }
    }
    return ret;
}

static void execute(char *cmd, char *args)
{
    if (!strcmp(cmd, "open")) {
        unsigned int ch;
        char *tok;
        char mode[20];

        tok = strtok(args, ",");
        if (tok)
            sscanf(tok, "%u", &ch);
        tok = strtok(NULL, ",");
        if (tok)
            sscanf(tok, "%s", channels[ch].name);
        tok = strtok(NULL, ",");
        if (tok) {
            sscanf(tok, "%s", mode);
            if (strstr(mode, "RDONLY"))
                channels[ch].mode = O_RDONLY;
            else if (strstr(mode, "WRONLY"))
                channels[ch].mode = O_WRONLY;
            else
                channels[ch].mode = O_RDWR;
            if (strstr(mode, "NONBLOCKED"))
                channels[ch].mode |= O_NONBLOCK;
        }
        channels[ch].rx = 0;
        channels[ch].most = 0;
        channels[ch].rx_errors = 0;
        channels[ch].tx = 0;
        channels[ch].tx_errors = 0;
        if (cfg.verbose)
            printf("Open channel ('%s', %u)\n", channels[ch].name, channels[ch].mode);
        channels[ch].fd = open(channels[ch].name, channels[ch].mode);
        if (channels[ch].fd == -1) {
            printf("Unable to open channel '%s'\n", channels[ch].name);
            exit(1);
        }
    } else if (!strcmp(cmd, "close")) {
        unsigned int ch;

        sscanf(args, "%u", &ch);
        if (channels[ch].fd != -1) {
            if (cfg.verbose)
                printf("Close channel '%s'\n", channels[ch].name);
            close(channels[ch].fd);
        }
    } else if (!strcmp(cmd, "wait")) {
        unsigned int ms;

        sscanf(args, "%u", &ms);
        if (cfg.verbose)
            printf("Wait %u ms\n", ms);
        usleep(ms * 1000);
    } else if (!strcmp(cmd, "waitForThreads")) {
        unsigned int ms;
        unsigned int i;

        sscanf(args, "%u", &ms);
        if (cfg.verbose)
            printf("Wait for threads %u ms\n", ms);
        while (ms) {
            for (i = 0; i < MAX_CHANNELS; i++) {
                if (channels[i].rx_thread || channels[i].tx_thread) {
                    usleep(10000);
                    if (ms > 10)
                        ms -= 10;
                    else
                        ms = 0;
                    break;
                }
            }
            if (i == MAX_CHANNELS)
                break;
        }
    } else if (!strcmp(cmd, "setPriority")) {
        unsigned int ch;
        unsigned char prio;
        char *tok;
        unsigned int val;

        tok = strtok(args, ",");
        if (tok)
            sscanf(tok, "%u", &ch);
        tok = strtok(NULL, ",");
        if (tok) {
            sscanf(tok, "%u", &val);
            channels[ch].prio = val;
        }
        if (devctl(channels[ch].fd, DCMD_IPC_GET_PRIORITY, &prio, 1, NULL) == 0) {
            if (channels[ch].prio != prio) {
                if (devctl(channels[ch].fd, DCMD_IPC_SET_PRIORITY, &channels[ch].prio, 1, NULL) == 0) {
                    if (cfg.verbose)
                        printf("Priority set to %d\n", channels[ch].prio);
                } else {
                    printf("Can't set priorityto %d\n", channels[ch].prio);
                }
            }
        } else {
            printf("Can't set priorityto %d\n", channels[ch].prio);
        }
    } else if (!strcmp(cmd, "verbose")) {
        unsigned int val;

        sscanf(args, "%u", &val);
        cfg.verbose = val;
        if (cfg.verbose)
            printf("Verbose %s\n", val ? "ON" : "OFF");
    } else if (!strcmp(cmd, "startup")) {
        char path[52];
        char drv[32];
        int fd;

        sscanf(args, "%s", drv);
        sprintf(path, "%s/onoff", drv);
        fd = open(path, O_RDONLY);
        if (fd == -1) {
            printf("Can't start driver '%s'", drv);
        } else {
            if (devctl(fd, DCMD_IPC_ON, NULL, 0, NULL))
                printf("Can't start driver '%s'", drv);
            else if (cfg.verbose)
                printf("Driver '%s' switched on\n", drv);
            close(fd);
        }
    } else if (!strcmp(cmd, "shutdown")) {
        char path[52];
        char drv[32];
        int fd;

        sscanf(args, "%s", drv);
        sprintf(path, "%s/onoff", drv);
        fd = open(path, O_RDONLY);
        if (fd == -1) {
            printf("Can't start driver '%s'", drv);
        } else {
            if (devctl(fd, DCMD_IPC_OFF, NULL, 0, NULL))
                printf("Can't stop driver '%s'", drv);
            else if (cfg.verbose)
                printf("Driver '%s' switched off\n", drv);
            close(fd);
        }
    } else if (!strcmp(cmd, "printStatistics")) {
        unsigned int ch;

        sscanf(args, "%u", &ch);
        if (cfg.verbose)
            printf("Statistics '%s'\n", channels[ch].name);
        if (cfg.verbose)
            printf("  %u messages received\n", channels[ch].rx);
        if (cfg.verbose)
            printf("  %u MOST messages received\n", channels[ch].most);
        if (cfg.verbose)
            printf("  %u errors received\n", channels[ch].rx_errors);
        if (cfg.verbose)
            printf("  %u messages transmitted\n", channels[ch].tx);
        if (cfg.verbose)
            printf("  %u errors in transmission\n", channels[ch].tx_errors);
    } else if (!strcmp(cmd, "write") || !strcmp(cmd, "writeWithThread")) {
        unsigned int ch;
        char *tok;
        unsigned int val;

        tok = strtok(args, ",");
        if (tok)
            sscanf(tok, "%u", &ch);
        tok = strtok(NULL, ",");
        if (tok)
            sscanf(tok, "%u", &channels[ch].tx_interval);
        tok = strtok(NULL, ",");
        if (tok)
            sscanf(tok, "%u", &channels[ch].tx_count);
        channels[ch].tx_length = 0;
        tok = strtok(NULL, ",");
        while (tok) {
            sscanf(tok, "%x", &val);
            channels[ch].data[channels[ch].tx_length] = val;
            channels[ch].tx_length++;
            tok = strtok(NULL, ",");
        }
        if (!strcmp(cmd, "write")) {
            tx_thread(&channels[ch]);
        } else {
            channels[ch].tx_thread = create_thread(tx_thread, &channels[ch], 10);
        }
    } else if (!strcmp(cmd, "read") || !strcmp(cmd, "readWithThread")) {
        unsigned int ch;
        char *tok;

        tok = strtok(args, ",");
        if (tok)
            sscanf(tok, "%u", &ch);
        tok = strtok(NULL, ",");
        if (tok)
            sscanf(tok, "%u", &channels[ch].rx_timeout);
        tok = strtok(NULL, ",");
        if (tok)
            sscanf(tok, "%u", &channels[ch].rx_count);
        if (!strcmp(cmd, "read"))
            rx_thread(&channels[ch]);
        else
            channels[ch].rx_thread = create_thread(rx_thread, &channels[ch], 10);
    }
}

static void *rx_thread(void *arg)
{
    struct channel *ch = arg;
    struct timespec start;
    struct timespec now;
    unsigned char buf[256];
    unsigned int n;
    int len;
    int i;

    if (cfg.verbose)
        printf("Read from '%s'\n", ch->name);
    if (cfg.verbose)
        printf("  Timeout: %u\n", ch->rx_timeout);
    if (cfg.verbose)
        printf("  Count  : %u\n", ch->rx_count);
    clock_gettime(CLOCK_REALTIME, &start);
    n = 0;
    while (ch->rx_count > n || ch->rx_count == 0) {
        len = read(ch->fd, buf, 254);
        if (len > 0) {
            if (cfg.verbose) {
                clock_gettime(CLOCK_REALTIME, &now);
                if (cfg.verbose)
                    printf("  %08u: %d bytes received",
                           (now.tv_sec - start.tv_sec) * 1000 + (now.tv_nsec - start.tv_nsec) / 1000000, len);
                for (i = 0; i < len; i++) {
                    if ((i & 15) == 0 && cfg.verbose)
                        printf("\n   ");
                    if (cfg.verbose)
                        printf("%02X ", buf[i]);
                }
                if (cfg.verbose)
                    printf("\n");
            }
            for (i = 0; i < len; i++) {
                if (buf[i] == 0xfa && buf[i + 1] == 0xde)
                    ch->most++;
            }
            n++;
            ch->rx++;
        } else if (len == -1 && errno != EINTR) {
            if (cfg.verbose)
                printf("  Error (%d, %s) in receiving data\n", errno, strerror(errno));
            ch->rx_errors++;
        } else {
            break;
        }
    }
    if (ch->rx_thread) {
        if (cfg.verbose)
            printf("Rx thread for '%s' terminated\n", ch->name);
        free(ch->rx_thread);
        ch->rx_thread = NULL;
    }
    return NULL;
}

static void *tx_thread(void *arg)
{
    struct channel *ch = arg;
    unsigned int n;
    char cmd = 'e';
    int done = 0;
    int len;

    if (cfg.verbose)
        printf("Write to '%s'\n", ch->name);
    if (cfg.verbose)
        printf("  Interval: %u\n", ch->tx_interval);
    if (cfg.verbose)
        printf("  Count   : %u\n", ch->tx_count);
    if (cfg.verbose)
        printf("  Data    :");
    for (n = 0; n < ch->tx_length; n++) {
        if (cfg.verbose)
            printf(" %02X", ch->data[n]);
    }
    if (cfg.verbose)
        printf("\n\n");
    n = 0;
    while (!done) {
        if (ch->tx_interval == 0 && ch->tx_count == 0) {
            printf("\r  Wait for command - ");
            cmd = getchar();
        } else if (ch->tx_count > n) {
            cmd = 'w';
        } else if (ch->tx_count <= n) {
            cmd = 'e';
        }
        switch (cmd) {
        case 'w':
            len = write(ch->fd, ch->data, ch->tx_length);
            if (len == -1) {
                if (errno != ENOMEM) {
                    ch->tx_errors++;
                    if (cfg.verbose)
                        printf("  Error in writting (%d, %s)\n", errno, strerror(errno));
                }
            } else {
                n++;
                ch->tx++;
                if (cfg.verbose)
                    printf("  %d bytes written\n", len);
            }
            if (ch->tx_interval)
                usleep(ch->tx_interval * 1000);
            break;
        case 'e':
            done = 1;
            break;
        case '?':
            printf("  Commands:\n");
            printf("    w - write a message\n");
            printf("    e - exit\n");
            printf("    ? - shows this menu\n");
            break;
        }
    }
    if (ch->tx_thread) {
        if (cfg.verbose)
            printf("Tx thread for '%s' terminated\n", ch->name);
        free(ch->tx_thread);
        ch->tx_thread = NULL;
    }
    return NULL;
}

static void process_line(char *line)
{
    char *cmd;
    char *args;
    char *p;
    int i;

    p = strchr(line, '#');
    if (p)
        *p = '\0';
    args = strchr(line, '(');
    if (!args)
        return;
    cmd = line;
    *args = '\0';
    args++;
    p = strchr(args, ')');
    if (p)
        *p = '\0';
    if (strchr(cmd, ' ')) {
        for (i = 0; i < strlen(cmd); i++) {
            if (cmd[i] != ' ') {
                cmd = cmd + i;
                break;
            }
        }
        for (i = 0; i < strlen(cmd); i++) {
            if (cmd[i] == ' ') {
                cmd[i] = '\0';
                break;
            }
        }
    }
    if (strchr(args, ' ')) {
        for (i = 0; i < strlen(args); i++) {
            if (args[i] != ' ') {
                args = args + i;
                break;
            }
        }
    }
    execute(cmd, args);
}

static pthread_t *create_thread(void *(*func)(void *), void *arg, int prio)
{
    pthread_t *thread;
    pthread_attr_t attr;
    struct sched_param param;
    pthread_t tid;

    thread = calloc(1, sizeof(pthread_t));
    if (thread) {
        tid = 0;
        pthread_attr_init(&attr);
        pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
        pthread_attr_setschedpolicy(&attr, SCHED_RR);
        pthread_attr_getschedparam(&attr, &param);
        param.sched_priority = prio;
        pthread_attr_setschedparam(&attr, &param);
        errno = pthread_create(&tid, &attr, func, arg);
        if (errno) {
            printf("Unable to create thread");
            free(thread);
            thread = NULL;
        } else {
            *thread = tid;
        }
    }
    return thread;
}

static void join_thread(pthread_t *thread)
{
    pthread_detach(*thread);
    pthread_join(*thread, NULL);
}
