/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(fmt, msg)                                                                    \
    do {                                                                                   \
        if (DBG->verbose > 0)                                                              \
            printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg); \
        else                                                                               \
            DBG->verbose = DBG->verbose;                                                   \
    } while (0)

struct wms_info {
    int valid;
    int mode;
    int rate;
};

extern const char msg_wms[] __asm__("s_0829862c");
extern const char fmt_trace[] __asm__("s_0829819c");
extern const char msg_bt_stripped[] __asm__("s_0829ab84");
extern const char msg_bt_connected[] __asm__("s_0829ab94");
extern const char msg_bt_4[] __asm__("s_0829aba4");
extern const char msg_bt_5[] __asm__("s_0829abac");

typedef unsigned int size_t;
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int strnicmp(const char *a, const char *b, size_t n);
char *strdup(const char *s);
char *str_rchr(const char *s, int c) __asm__("FUN_08062de0");
int open(const char *path, int flags, ...);
int devctl(int fd, int dcmd, void *data, int size, int *info);
int *__get_errno_ptr(void);
int close(int fd);
void free(void *p);

int wms_bt_rate(const char *url, int *mode) __asm__("FUN_0805e828");

int wms_bt_rate(const char *url, int *mode)
{
    char *dev;
    char *p;
    int rate = -1;
    struct wms_info info;
    int connected;
    int fd = -1;

    if (!strnicmp(url, msg_wms, 4))
        url += 4;
    if ((dev = strdup(url))) {
        while ((p = str_rchr(dev, '/')) && p[1] == 0)
            *p = 0;
        TRACE(fmt_trace, msg_bt_stripped);
        if ((fd = open(dev, 0)) != -1) {
            if (devctl(fd, 0x4004051e, &connected, sizeof connected, 0) == 0 && connected) {
                TRACE(fmt_trace, msg_bt_connected);
                rate = 0;
                if (devctl(fd, 0x400c0520, &info, sizeof info, 0) == 0 && info.valid == 1) {
                    TRACE(fmt_trace, msg_bt_4);
                    if (mode) {
                        if (info.mode == 1)
                            *mode = 1;
                        else if (info.mode == 0)
                            *mode = 0;
                        else if (info.mode == 3)
                            *mode = 3;
                        TRACE(fmt_trace, msg_bt_5);
                    }
                    switch (info.rate) {
                    case 0:
                        rate = 44100;
                        break;
                    case 1:
                        rate = 48000;
                        break;
                    default:
                        rate = 0;
                        break;
                    }
                }
            }
            close(fd);
        } else if (*__get_errno_ptr() == 2) {
            rate = -2;
        }
        free(dev);
    }
    return rate;
}
