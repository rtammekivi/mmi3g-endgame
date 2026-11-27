/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: open=0x08045d38 close=0x08045e10 ioctl=0x08045018 __get_errno_ptr=0x08045684 strerror=0x080450b4 memset=0x08045954 strlen=0x08045d20 __stackavail=0x080453d8 sprintf=0x08045aec pread=0x08045b94 delay=0x08045a8c */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACEL(level, fmt, ...) \
    if (DBG->verbose > level) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose
#define TRACE(fmt, ...) TRACEL(0, fmt, __VA_ARGS__)

struct cam_pass {
    int flags;
    unsigned char x4[3];
    unsigned char status;
    int x8;
    int xc;
    int x10;
    unsigned char x14;
    unsigned char cdb_len;
    short x16;
    int x18;
    int x1c;
    int x20;
    unsigned char cdb[12];
};

extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_region_open[] __asm__("s_0829d778");
extern const char msg_region_ioctl_ok[] __asm__("s_0829d7a8");
extern const char msg_region_detected[] __asm__("s_0829d7c4");
extern const char msg_region_cdb_zero[] __asm__("s_0829d7fc");
extern const char msg_region_failed[] __asm__("s_0829d82c");
extern const char msg_region_errno[] __asm__("s_0829d868");
extern const char msg_region_close[] __asm__("s_0829d884");
extern const char fmt_path[] __asm__("s_0829d8b8");
extern const char msg_ifo_open[] __asm__("s_0829d8c0");
extern const char msg_ifo_region[] __asm__("s_0829d8ec");
extern const char msg_ifo_close[] __asm__("s_0829d924");
extern const char msg_ifo_no_region[] __asm__("s_0829d950");
extern const char msg_ifo_missing[] __asm__("s_0829d970");
extern const char *ifo_files[] __asm__("d_082c471c");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
int open(const char *path, int flags, ...);
int close(int fd);
int ioctl(int fd, int cmd, ...);
int *__get_errno_ptr(void) __attribute__((__const__));
char *strerror(int e);
unsigned strlen(const char *s);
unsigned __stackavail(void);
int sprintf(char *buf, const char *fmt, ...);
int pread(int fd, void *buf, unsigned n, long off);
int delay(unsigned ms);
}
int get_hard_region(const char *path, int *region) __asm__("FUN_080698d0");
int get_region(const char *dev, int *region) __asm__("FUN_08069cdc");

#define errno (*__get_errno_ptr())
#define alloca(s) ((((s) + 3) & ~3) < __stackavail() ? __builtin_alloca(s) : 0)

int get_hard_region(const char *path, int *region)
{
    int fd;
    int ret;
    struct cam_pass ccb;
    int len;
    unsigned char *cdb;

    ret = -1;
    fd = open(path, 0);
    if (fd > -1) {
        memset(&ccb, 0, 36);
        TRACE(msg_region_open, fd);
        ccb.flags = 96;
        ccb.x10 = 0;
        ccb.x16 = 0;
        ccb.x18 = 0;
        ccb.x14 = 0;
        ccb.x1c = 36;
        memset(cdb = ccb.cdb, 0, ccb.cdb_len = 12);
        cdb[0] = 0xad;
        cdb[7] = 1;
        cdb[9] = ccb.x20 = 8;
        if (ioctl(fd, 0xc0340c07, &ccb) != -1 && (ccb.status & 63) == 1) {
            TRACEL(1, fmt_line, msg_region_ioctl_ok);
            if (ccb.cdb[4]) {
                *region = (unsigned char)~ccb.cdb[5];
                TRACEL(1, msg_region_detected, *region, *region);
                ret = 0;
            } else {
                TRACE(fmt_line, msg_region_cdb_zero);
            }
        } else {
            TRACE(msg_region_failed, errno, strerror(errno));
            TRACE(msg_region_errno, errno, strerror(errno));
        }
        close(fd);
        TRACE(msg_region_close, fd);
    }
    if (ret)
        errno = 89;
    return ret;
}

int get_region(const char *dev, int *region)
{
    char *path;
    int fd;
    int i;
    int ret;
    int tries;

    fd = -1;
    ret = -1;
    tries = 6;
    while (--tries != -1) {
        ret = get_hard_region(dev, region);
        if (ret) {
        path = (char *)alloca(__builtin_strlen(dev) + 23);
        for (i = 0; ifo_files[i]; i++) {
            sprintf(path, fmt_path, dev, ifo_files[i]);
            fd = open(path, 0);
            if (fd > -1) {
                TRACE(msg_ifo_open, fd);
                if (pread(fd, region, 1, 35) != -1) {
                    *region ^= 255;
                    TRACEL(2, msg_ifo_region, *region, *region);
                    close(fd);
                    TRACE(msg_ifo_close, fd);
                    return 0;
                }
                TRACEL(2, fmt_line, msg_ifo_no_region);
                close(fd);
                TRACE(msg_ifo_close, fd);
            }
        }
        if (fd == -1)
            TRACE(fmt_line, msg_ifo_missing);
        } else
            return 0;
        delay(250);
    }
    errno = 89;
    return -1;
}
