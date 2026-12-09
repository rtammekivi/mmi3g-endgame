#include "proc_scriptlauncher.h"

#ifdef __USAGE
This is the usemessage of the sample app
#endif

FILE *fp1;
FILE *fp2;
int reserved1;
pid_t script_pid;
char script_path[168];
struct timespec start_time;
struct timespec now_time;
int reserved2;

static char unused_buf[20];
static char itoa_buf[20];
static int ret;
static char script_name[20];

static int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGQUIT, SIGABRT, 0 };

int open_medialauncher_USB(void)
{
    int fd;

    fd = open("/dev/medialauncher", O_RDWR | O_NONBLOCK);
    if (fd == -1) {
        hb_info("open failed, errno = %d, %s\n", errno, strerror(errno));
        return -1;
    }
    ret = write(fd, itoa(8, itoa_buf, 10), 4);
    if (ret == -1) {
        hb_info("writing to medialauncher failed!");
        return -1;
    }
    return fd;
}

int open_medialauncher_SD(void)
{
    int fd;

    fd = open("/dev/medialauncher", O_RDWR | O_NONBLOCK);
    if (fd == -1) {
        hb_info("open failed, errno = %d, %s\n", errno, strerror(errno));
        return -1;
    }
    ret = write(fd, itoa(441, itoa_buf, 10), 4);
    if (ret == -1) {
        hb_info("writing to medialauncher failed!");
        return -1;
    }
    return fd;
}

void end_process(int status)
{
    hb_process_terminated();
    exit(status);
}

void signal_handler(int sig)
{
    hb_slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", sig);
    end_process(0);
}

int wait_medialauncher(int fd)
{
    fd_set rfds;
    struct timeval tv;
    int n;
    register long t __asm__("r3");

    t = 4;
    tv.tv_sec = t;
    t = 0;
    tv.tv_usec = t;
    FD_ZERO(&rfds);
    FD_SET(fd, &rfds);
    n = select(fd + 1, &rfds, NULL, NULL, &tv);
    if (n > 0 && !FD_ISSET(fd, &rfds))
        n = 0;
    return n;
}

void script_location(const char *event, char *path)
{
    const char *script = "/copie_scr.sh";
    int i;
    int j;

    for (i = 0; event[i + 12]; i++) {
        path[i] = event[i + 12];
        script_name[i] = event[i + 12];
    }
    script_name[i - 1] = 0;
    j = i - 1;
    for (i = 0; script[i]; i++) {
        path[j] = script[i];
        j++;
    }
}

int medialauncher_event(char *event, int len)
{
    char *script;

    if (len < 12 || strlen(event) < 12) {
        hb_info("event too short\n");
        return -1;
    }
    switch (event[0]) {
    case 'A':
        clock_gettime(CLOCK_REALTIME, &now_time);
        if (now_time.tv_sec - start_time.tv_sec > 10) {
            hb_info("ATTACH: [%s]\n", event);
            script_location(event, script_path);
            if (access(script_path, F_OK) == 0) {
                script = script_decoder(script_path);
                if (script != NULL)
                    script_pid = spawnl(P_NOWAITO, "/bin/ksh", "ksh", script, script_name, NULL);
            }
        } else {
            hb_info("SWITCH BREAK LK");
        }
        break;
    case 'R':
        hb_info("REMOVE: [%s]", event);
        break;
    }
    return 0;
}

int read_medialauncher(int fd)
{
    char buf[200];
    int *p = &ret;

    memset(buf, 0, sizeof(buf));
    __asm__ volatile ("");
    {
        register int a __asm__("r4") = fd;
        __asm__ volatile ("");
        *p = read(a, buf, sizeof(buf));
    }
    if (*p != 0) {
        if (*p < 0)
            hb_info("could not read from medialauncher!\n");
        else
            medialauncher_event(buf, sizeof(buf));
    }
    return ret;
}

int main(int argc, char *argv[])
{
    int fd_sd;
    int fd_usb;
    int i;

    clock_gettime(CLOCK_REALTIME, &start_time);
    hb_process_started();
    hb_info("Label: %s QNX: %s Built: %s", hb_get_info("PLABEL"), hb_get_info("QNX_LABEL"), hb_get_info("DATE"));
    for (i = 0; signals[i]; i++) {
        if (signal(signals[i], signal_handler) == SIG_ERR)
            hb_error("Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i, errno, strerror(errno));
    }
    fd_sd = open_medialauncher_SD();
    fd_usb = open_medialauncher_USB();
    for (;;) {
        do {
            if (fd_sd > -1) {
                if (read_medialauncher(fd_sd) < 0) {
                    hb_info("open_medialauncher_SD()\n");
                    break;
                }
                if (wait_medialauncher(fd_sd) < 0) {
                    hb_info("[SD]in der if Bedingung \"0 > wait_return_wert\"\n");
                    break;
                }
            }
            if (fd_usb > -1) {
                if (read_medialauncher(fd_usb) < 0) {
                    hb_info("open_medialauncher_USB()\n");
                    break;
                }
                if (wait_medialauncher(fd_usb) < 0) {
                    hb_info("[USB]in der if Bedingung \"0 > wait_return_wert\"\n");
                    break;
                }
            }
        } while ((fd_sd == -1 || fd_usb == -1) == 0);
        hb_info("Disconnected from medialauncher, attempting to reconnect\n");
        if (fd_usb == -1) {
            hb_info("medialaunch_fd_SD open failed, massage from scriptlauncher\n");
            close(fd_usb);
            fd_usb = open_medialauncher_USB();
            hb_info("Try to open_medialauncher_USB() again\n");
        }
        if (fd_sd == -1) {
            hb_info("medialaunch_fd_SD open failed, massage from scriptlauncher\n");
            close(fd_sd);
            fd_sd = open_medialauncher_SD();
            hb_info("Try to open_medialauncher_SD() again\n");
        }
        sleep(2);
    }
}
