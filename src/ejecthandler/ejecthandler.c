#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>
#include <devctl.h>
#include <sys/slog.h>
#include <sys/neutrino.h>

#define SLOGC(n) _SLOG_SETCODE(20001, n)

#define LOADER_UNKNOWN 0
#define LOADER_INITIALISING 1
#define LOADER_NO_DISC 2
#define LOADER_DISC_EJECTED 3
#define LOADER_DISC_LOADED 4
#define LOADER_DISC_IN_A_SLOT 5
#define LOADER_LOAD_EJECT_FAILURE 6

typedef struct {
    int handle;
    int status;
    char data[252];
    unsigned mask;
    int reserved;
} loader_info_t;

typedef struct {
    char data[196];
    char vendor[184];
} drive_info_t;

#define DCMD_DRV_INSERT __DION(0x05, 0)
#define DCMD_DRV_EJECT __DION(0x05, 2)
#define DCMD_DRV_LOADER_STATUS __DIOTF(0x05, 6, loader_info_t)
#define DCMD_DRV_LOADER_QUEUE __DIOTF(0x05, 7, loader_info_t)
#define DCMD_DRV_DRIVE_INFO __DIOF(0x05, 8, drive_info_t)
#define DCMD_DRV_NOTIFY_CREATE __DIOTF(0x05, 9, int)
#define DCMD_DRV_NOTIFY_DESTROY __DIOT(0x05, 10, int)

int running = 1;
int timeout = 15;
int threadid = 0;
int loadedFlag = 0;
timer_t timerid = 0;
int errseverity = _SLOG_ERROR;
int hbdrvfd = -1;
int severity = _SLOG_DEBUG2;
int check = 0;
int notifbuf = 0;
int ipcfd = -1;

int touch(const char *path)
{
    int fd;
    int result = -1;
    char c;

    fd = open(path, O_RDWR | O_CREAT, 0666);
    if (fd >= 0) {
        slogf(SLOGC(944), severity, "EJECTHANDLER touch: open file success! FileHandle: %d", fd);
        result = 0;
        c = '1';
        write(fd, &c, 1);
        close(fd);
    }
    slogf(SLOGC(945), severity, "EJECTHANDLER touch: File: %d, Result: %d", fd, result);
    return result;
}

const char *statusString(int status)
{
    switch (status) {
    case LOADER_UNKNOWN:
        return "UNKNOWN";
    case LOADER_INITIALISING:
        return "INITIALISING";
    case LOADER_NO_DISC:
        return "NO_DISC";
    case LOADER_DISC_EJECTED:
        return "DISC_EJECTED";
    case LOADER_DISC_LOADED:
        return "DISC_LOADED";
    case LOADER_DISC_IN_A_SLOT:
        return "DISC_IN_A_SLOT";
    case LOADER_LOAD_EJECT_FAILURE:
        return "LOAD_EJECT_FAILURE";
    }
    return "can't get status";
}

int createNotificationBuffer(int fd, int *buf)
{
    int ret = 0;

    slogf(SLOGC(949), severity, "EJECTHANDLER: createNotificationBuffer");
    ret = devctl(fd, DCMD_DRV_NOTIFY_CREATE, buf, sizeof(int), NULL);
    return ret;
}

int getLoaderInfoQueue(int fd, loader_info_t *info)
{
    if (info == NULL)
        return 1;
    slogf(SLOGC(949), severity, "EJECTHANDLER: getLoaderInfoQueue");
    return devctl(fd, DCMD_DRV_LOADER_QUEUE, info, sizeof(*info), NULL);
}

int getDriveInfo(int fd, drive_info_t *info)
{
    if (info == NULL)
        return 1;
    return devctl(fd, DCMD_DRV_DRIVE_INFO, info, sizeof(*info), NULL);
}

int getLoaderStatus(int fd, loader_info_t *info)
{
    if (info == NULL)
        return 1;
    return devctl(fd, DCMD_DRV_LOADER_STATUS, info, sizeof(*info), NULL);
}

int insertDisc(int fd)
{
    int ret = 0;
    int data = 0;

    ret = devctl(fd, DCMD_DRV_INSERT, &data, sizeof(data), NULL);
    return ret;
}

int ejectDisc(int fd)
{
    int ret = 0;
    int data = 0;

    if (check == 0)
        loadedFlag = 1;
    ret = devctl(fd, DCMD_DRV_EJECT, &data, sizeof(data), NULL);
    return ret;
}

void *checkLoaderStatus(void *arg)
{
    int fd = (int)arg;
    loader_info_t info;
    int buf;
    int ret;
    int trial;
    unsigned mask;

    slogf(SLOGC(949), severity, "EJECTHANDLER: checkLoaderStatus started!");
    buf = 1;
    if (createNotificationBuffer(hbdrvfd, &buf))
        slogf(SLOGC(946), severity, "EJECTHANDLER: createNotificationBuffer failed");
    notifbuf = buf;
    slogf(SLOGC(946), severity, "EJECTHANDLER: checkLoaderStatus NotifBuf: %d\n", buf);
    for (;;) {
        info.handle = notifbuf;
        ret = getLoaderInfoQueue(fd, &info);
        slogf(SLOGC(931), severity, "EJECTHANDLER: getLoaderInfoQueue result: %d\n", ret);
        slogf(SLOGC(948), severity, "EJECTHANDLER checkLoaderStatus: %s", statusString(info.status));
        mask = info.mask;
        if (mask & 4) {
            slogf(SLOGC(950), severity, "EJECTHANDLER checkLoaderStatus changed disc status!!!");
            if (info.status == LOADER_DISC_LOADED) {
                loadedFlag = 1;
            } else {
                if (info.status == LOADER_NO_DISC || info.status == LOADER_DISC_EJECTED)
                    loadedFlag = 0;
                if (info.status == LOADER_LOAD_EJECT_FAILURE && loadedFlag == 0) {
                    for (trial = 0; trial < 2; trial++) {
                        check = 1;
                        slogf(SLOGC(928), severity, "EJECTHANDLER error insert: loadedFlag == %d", loadedFlag);
                        ejectDisc(fd);
                        slogf(SLOGC(924), severity, "EJECTHANDLER error insert: trial %d", trial);
                        delay(1000);
                        insertDisc(fd);
                        delay(5000);
                        getLoaderStatus(fd, &info);
                        slogf(SLOGC(926), severity, "EJECTHANDLER error insert: getLoaderStatus: %s\n",
                              statusString(info.status));
                        if (info.status == LOADER_DISC_LOADED || info.status == LOADER_UNKNOWN) {
                            trial = 2;
                            slogf(SLOGC(929), severity, "EJECTHANDLER error insert: SUCCESS!!! GetLoaderStatus: %s\n",
                                  statusString(info.status));
                            if (info.status == LOADER_DISC_LOADED)
                                loadedFlag = 1;
                        }
                    }
                    if (info.status != LOADER_DISC_LOADED && info.status != LOADER_UNKNOWN) {
                        ejectDisc(fd);
                        slogf(SLOGC(941), severity, "EJECTHANDLER error insert: FAILURE!!! GetLoaderStatus: %s\n",
                              statusString(info.status));
                    }
                    check = 0;
                } else if (info.status == LOADER_LOAD_EJECT_FAILURE && loadedFlag == 1) {
                    for (trial = 0; trial < 2; trial++) {
                        check = 1;
                        slogf(SLOGC(933), severity, "EJECTHANDLER error eject: loadedFlag == %d", loadedFlag);
                        insertDisc(fd);
                        slogf(SLOGC(934), severity, "EJECTHANDLER error eject: trial %d", trial);
                        delay(1000);
                        ejectDisc(fd);
                        delay(5000);
                        getLoaderStatus(fd, &info);
                        slogf(SLOGC(936), severity, "EJECTHANDLER error eject: getLoaderStatus: %s\n",
                              statusString(info.status));
                        if (info.status == LOADER_DISC_EJECTED) {
                            trial = 2;
                            slogf(SLOGC(937), severity, "EJECTHANDLER error eject: SUCCESS!!!");
                        }
                    }
                    if (info.status != LOADER_NO_DISC && info.status != LOADER_DISC_EJECTED) {
                        insertDisc(fd);
                        slogf(SLOGC(938), severity, "EJECTHANDLER error eject: FAILURE!!! GetLoaderStatus: %s\n",
                              statusString(info.status));
                    }
                    loadedFlag = 0;
                    check = 0;
                }
            }
        } else {
            slogf(SLOGC(947), severity, "EJECTHANDLER error: Mask status: %x\n", mask);
        }
    }
}

int destroyNotificationBuffer(int fd)
{
    int ret = 0;

    slogf(SLOGC(949), severity, "EJECTHANDLER: destroyNotificationBuffer");
    ret = devctl(fd, DCMD_DRV_NOTIFY_DESTROY, &notifbuf, sizeof(notifbuf), NULL);
    return ret;
}

void signalHandler(int sig);

void usage(char *name)
{
    system("use ejecthandler");
}

int main(int argc, char *argv[])
{
    char buf[256];
    loader_info_t info;
    drive_info_t drive;
    struct sigaction sa;
    struct itimerspec its;
    sigset_t set;
    int ret = 0;
    int c;

    sigemptyset(&set);
    sigaddset(&set, SIGINT);
    sigaddset(&set, SIGTERM);
    sigaddset(&set, SIGQUIT);
    sigaddset(&set, SIGHUP);
    sigaddset(&set, SIGKILL);
    sigaddset(&set, SIGABRT);
    sigaddset(&set, SIGTSTP);
    sigaddset(&set, SIGALRM);
    sa.sa_flags = 0;
    sa.sa_mask = set;
    sa.sa_handler = signalHandler;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGHUP, &sa, NULL);
    sigaction(SIGKILL, &sa, NULL);
    sigaction(SIGABRT, &sa, NULL);
    sigaction(SIGTSTP, &sa, NULL);
    sigaction(SIGALRM, &sa, NULL);

    while ((c = getopt(argc, argv, ":dht:")) != -1) {
        switch (c) {
        case 'h':
            usage(argv[0]);
            return 0;
        case 'd':
            severity = 8;
            errseverity = 8;
            break;
        case 't':
            timeout = atoi(optarg);
            break;
        case ':':
            printf("-%c without value\n\n", optopt);
            puts("use -h for help");
            return 1;
        case '?':
            printf("unknown arg %c\n\n", optopt);
            puts("use -h for help");
            return 1;
        }
    }

    slogf(SLOGC(904), severity, "EJECTHANDLER: starting ...");
    ipcfd = open("/dev/ipc/ch8", O_RDONLY);
    if (ipcfd == -1) {
        slogf(SLOGC(905), errseverity, "EJECTHANDLER: ERROR: /dev/ipc/ch8 not available");
        return 1;
    }
    slogf(SLOGC(906), severity, "EJECTHANDLER: IPC CH8 channel opened for reading");
    hbdrvfd = open("/srv/hbdrv0", O_RDWR);
    if (hbdrvfd == -1) {
        slogf(SLOGC(907), errseverity, "EJECTHANDLER: ERROR: srv/hbdrv0 not available");
        close(ipcfd);
        return 1;
    }
    slogf(SLOGC(908), severity, "EJECTHANDLER: /srv/hbdrv0 opened for read/write");
    if (touch("/dev/shmem/ejecthandler_installed") == 0) {
        slogf(SLOGC(909), severity, "EJECTHANDLER: interface installed");
        ret = getLoaderStatus(hbdrvfd, &info);
        if (ret == 0 && (info.status == LOADER_DISC_EJECTED || info.status == LOADER_UNKNOWN)) {
            slogf(SLOGC(909), severity, "EJECTHANDLER: waiting for disk ...");
            timer_create(CLOCK_REALTIME, NULL, &timerid);
            its.it_value.tv_sec = 7;
            its.it_value.tv_nsec = 0;
            its.it_interval.tv_sec = 0;
            its.it_interval.tv_nsec = 0;
            timer_settime(timerid, 0, &its, NULL);
        }
        getDriveInfo(hbdrvfd, &drive);
        slogf(SLOGC(932), severity, "EJECTHANDLER: Drive Info: VendorID %s\n", drive.vendor);
        if (strncmp(drive.vendor, "Philips", 7) == 0) {
            threadid = ThreadCreate(0, checkLoaderStatus, (void *)hbdrvfd, NULL);
            slogf(SLOGC(931), severity, "EJECTHANDLER: ThreadId start: %d\n", threadid);
        } else {
            slogf(SLOGC(932), severity, "EJECTHANDLER: DVD Drive... \n");
        }
        for (;;) {
            ret = read(ipcfd, buf, 254);
            getLoaderStatus(hbdrvfd, &info);
            if (ret > 0 && info.status != LOADER_DISC_EJECTED && buf[2] == 2) {
                ret = getLoaderStatus(hbdrvfd, &info);
                slogf(SLOGC(910), severity, "EJECTHANDLER: getLoaderInfo_result: %s,  getLoaderStatus: %s",
                      strerror(ret), statusString(info.status));
                if (ret == 0 && ejectDisc(hbdrvfd) == 0) {
                    slogf(SLOGC(913), severity, "EJECTHANDLER: no autoinsert drive detected. Start timer %ds", timeout);
                    timer_gettime(timerid, &its);
                    if (its.it_value.tv_sec < timeout)
                        timer_delete(timerid);
                    timer_create(CLOCK_REALTIME, NULL, &timerid);
                    its.it_value.tv_sec = timeout;
                    its.it_value.tv_nsec = 0;
                    its.it_interval.tv_sec = 0;
                    its.it_interval.tv_nsec = 0;
                    timer_settime(timerid, 0, &its, NULL);
                }
            }
        }
    }
    slogf(SLOGC(915), errseverity, "EJECTHANDLER: no memory?");
    insertDisc(hbdrvfd);
    close(ipcfd);
    close(hbdrvfd);
    return 1;
}

void signalHandler(int sig)
{
    loader_info_t info;
    int productionMode = 0;
    int fd;
    int ret = 0;

    if (running) {
        fd = open("/tmp/productionMode", O_RDONLY);
        if (fd >= 0) {
            productionMode = 1;
            close(fd);
            puts("EJECTHANDLER: productionMode active");
        }
        if (sig == SIGALRM) {
            timer_delete(timerid);
            slogf(SLOGC(916), errseverity, "EJECTHANDLER: retract timer expired");
            getLoaderStatus(hbdrvfd, &info);
            slogf(SLOGC(931), severity, "EJECTHANDLER: insert???: %s, Check: %d", statusString(info.status), check);
            if ((info.status == LOADER_DISC_EJECTED || info.status == LOADER_LOAD_EJECT_FAILURE) && check == 0)
                if (productionMode == 0) {
                    ret = insertDisc(hbdrvfd);
                    slogf(SLOGC(914), severity, "EJECTHANDLER: insert result: %s", strerror(ret));
                }
        } else {
            running = 0;
            slogf(SLOGC(916), errseverity, "EJECTHANDLER: signal %d catched", sig);
            puts("EJECTHANDLER: shutting down ...");
            ret = getLoaderStatus(hbdrvfd, &info);
            printf("EJECTHANDLER: getLoaderInfo_result: %s,  getLoaderStatus: %s\n", strerror(ret),
                   statusString(info.status));
            if (productionMode == 0) {
                if (ret == 0 && (info.status == LOADER_DISC_EJECTED || info.status == LOADER_UNKNOWN)) {
                    puts("EJECTHANDLER: waiting for disk ...");
                    sleep(10);
                }
                slogf(SLOGC(917), errseverity, "EJECTHANDLER: insert disc if in slot");
                insertDisc(hbdrvfd);
                getLoaderStatus(hbdrvfd, &info);
                while (info.status == LOADER_DISC_EJECTED) {
                    getLoaderStatus(hbdrvfd, &info);
                    delay(100);
                }
            }
            if (notifbuf)
                destroyNotificationBuffer(hbdrvfd);
            slogf(SLOGC(918), errseverity,
                  "EJECTHANDLER: close all file handles and remove interface /dev/shmem/ejecthandler_installed\n");
            close(ipcfd);
            close(hbdrvfd);
            remove("/dev/shmem/ejecthandler_installed");
            slogf(SLOGC(918), errseverity, "EJECTHANDLER: bye ...\n");
            touch("/dev/shmem/ejecthandler_stopped");
            printf("EJECTHANDLER: stopped");
            exit(0);
        }
    }
}
