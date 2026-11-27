#ifndef IOM_GRAPH_H
#define IOM_GRAPH_H

#define DCMD_IOM_SET_PARAM 0x80080f03
#define DCMD_IOM_START 0x0f06
#define DCMD_IOM_STOP 0x0f07
#define DCMD_IOM_ATTACH 0x80040f20
#define DCMD_IOM_DETACH 0x80040f21
#define DCMD_IOM_REGISTER 0xc0040f00
#define DCMD_IOM_INFO 0x40100f11
#define DCMD_IOM_LINK 0x80040f01
#define DCMD_IOM_RESET 0x0f02
#define DCMD_IOM_ALIAS 0x80080f40
#define DCMD_IOM_CREATE 0x800a0f41
#define DCMD_IOM_PAUSE 0x80040f0a
#define DCMD_IOM_RESUME 0x80040f0b
#define DCMD_IOM_SPEED 0x80040fa0
#define DCMD_IOM_SET_VOLUME 0x80080f22
#define DCMD_IOM_GET_VOLUME 0xc0080f23
#define DCMD_IOM_STATUS 0x40200f08
#define DCMD_IOM_SEEK 0x80100f0e
#define DCMD_IOM_TRACK_SEEK 0x80100f64
#define DCMD_IOM_CHAPTER_SEEK 0x80100f65
#define DCMD_IOM_POSITION 0x40380f66
#define DCMD_IOM_DURATION 0x40180f09
#define DCMD_IOM_STREAM_INFO 0x40100f61
#define DCMD_IOM_TRACK_INFO 0xc0180f62
#define DCMD_IOM_CHAPTER_INFO 0xc0200f63
#define DCMD_IOM_SET_WINDOW 0x80100f0f
#define DCMD_IOM_GET_WINDOW 0x40100f10
#define DCMD_IOM_SET_MODE 0x80040f0c
#define DCMD_IOM_GET_MODE 0x40040f0d
#define DCMD_IOM_SET_URL 0x80040fc0
#define DCMD_IOM_SET_LANGUAGE 0x80040f60
#define DCMD_IOM_GET_PARAM 0xc0080f04
#define DCMD_IOM_CAPS 0x40080f80
#define DCMD_IOM_STREAM_CAPS 0xc0380f81
#define DCMD_IOM_FORMATS 0x40500f86
#define DCMD_IOM_STREAM_FORMAT 0x40680f82
#define DCMD_IOM_COUNTERS 0x400c0fa1
#define DCMD_IOM_STREAM_SELECT 0x80080f83
#define DCMD_IOM_STREAM_ENABLE 0x80080f84
#define DCMD_IOM_STREAM_DISABLE 0x80080f85
#define DCMD_IOM_SET_CONFIG 0x80340fa2
#define DCMD_IOM_GET_CONFIG 0x40440fa3
#define DCMD_IOM_READ 0x40040f67
#define DCMD_IOM_WRITE 0x80040f68
#define DCMD_IOM_TRANSACT 0xc0080f05
#define DCMD_IOM_TIMES 0x40100f13
#define DCMD_IOM_STATE 0x40040f14
#define DCMD_IOM_SET_FLAGS 0x80080f15

typedef struct {
    void *iov_base;
    unsigned iov_len;
} iov_t;

#define SETIOV(iov, base, len) ((iov)->iov_base = (void *)(base), (iov)->iov_len = (len))
#define errno (*__get_errno_ptr())

unsigned strlen(const char *s) __asm__("FUN_0804cc08");
int devctl(int fd, int dcmd, void *data, unsigned size, int *info) __asm__("FUN_0804acdc");
int devctlv(int fd, int dcmd, int sparts, int rparts, const iov_t *sv, const iov_t *rv, int *info)
    __asm__("FUN_0804c188");
int *__get_errno_ptr(void) __asm__("FUN_0804acc0");
int open(const char *path, int oflag, ...) __asm__("FUN_0804cc5c");
int fcntl(int fd, int cmd, ...) __asm__("FUN_0804cff8");
int unlink(const char *path) __asm__("FUN_0804b1e4");
int close(int fd) __asm__("FUN_0804d12c");
int snprintf(char *buf, unsigned size, const char *fmt, ...) __asm__("FUN_080492f0");

#define ENAMETOOLONG 78
#define EINVAL 22
#define EILSEQ 88
#define NULL ((void *)0)

typedef struct {
    const char *names[16];
    unsigned short type;
    unsigned char major;
    unsigned char minor;
    unsigned short a;
    unsigned short b;
} iom_graph_desc_t;

typedef struct {
    long long v[4];
} iom_time_t;

typedef struct {
    long long v[3];
} iom_pos_t;

typedef struct {
    long long v[2];
} iom_track_t;

typedef struct {
    long long id;
    char **strings;
    void *formats;
    void *streams;
    int reserved;
    char *data;
    unsigned size;
} iom_buffer_t;

void free(void *p);

int iom_devctl_iov(int fd, int dcmd, int parts, const iov_t *iov) __asm__("FUN_089f5380");
int iom_devctl_int(int fd, int dcmd, int value) __asm__("FUN_089f5400");
int iom_devctl_none(int fd, int dcmd) __asm__("FUN_089f5460");
int iom_devctl_data(int fd, int dcmd, void *data, unsigned size) __asm__("FUN_089f54c0");
int iom_devctl_sendrecv(int fd, int dcmd, const void *send, unsigned slen, void *recv, unsigned rlen)
    __asm__("FUN_089f5520");

int iom_open(const char *path, int flags) __asm__("FUN_089f55a0");
int iom_control_open(const char *name, int flags) __asm__("FUN_089f5680");
int iom_graph_open(const char *dir, const char *name, int flags) __asm__("FUN_089f5720");
int iom_graph_close(int fd) __asm__("FUN_089f57e0");
int iom_control_close(int fd) __asm__("FUN_089f5800");
int iom_graph_info(int fd, void *info) __asm__("FUN_089f5820");
int iom_graph_attach(int fd, const char *name) __asm__("FUN_089f5860");
int iom_graph_detach(int fd, int handle) __asm__("FUN_089f5900");
int iom_graph_link(int fd, const char *name, long long value) __asm__("FUN_089f5940");
int iom_graph_reset(int fd) __asm__("FUN_089f59a0");
int iom_graph_alias(int fd, const char *name, const char *alias) __asm__("FUN_089f59c0");
int iom_graph_create(int fd, const iom_graph_desc_t *desc) __asm__("FUN_089f5a60");
int iom_graph_start(int fd) __asm__("FUN_089f5b60");
int iom_graph_stop(int fd) __asm__("FUN_089f5b80");
int iom_graph_pause(int fd, int value) __asm__("FUN_089f5ba0");
int iom_graph_resume(int fd, int value) __asm__("FUN_089f5be0");
int iom_graph_set_speed(int fd, int value) __asm__("FUN_089f5c20");
int iom_graph_set_volume(int fd, int channel, int *value) __asm__("FUN_089f5c60");
int iom_graph_get_volume(int fd, int channel, int *value) __asm__("FUN_089f5ca0");
int iom_graph_status(int fd, void *status) __asm__("FUN_089f5ce0");
int iom_graph_seek(int fd, int whence, int flags, long long position) __asm__("FUN_089f5d20");
int iom_track_seek(int fd, unsigned short track, long long position) __asm__("FUN_089f5d60");
int iom_chapter_seek(int fd, unsigned short track, unsigned short chapter, long long position)
    __asm__("FUN_089f5da0");
int iom_graph_position(int fd, iom_time_t *time, iom_pos_t *pos) __asm__("FUN_089f5de0");
int iom_graph_duration(int fd, void *duration) __asm__("FUN_089f5e60");
int iom_graph_stream_info(int fd, void *info) __asm__("FUN_089f5ea0");
int iom_track_info(int fd, unsigned short track, iom_track_t *info) __asm__("FUN_089f5ee0");
int iom_chapter_info(int fd, unsigned short track, unsigned short chapter, iom_pos_t *info)
    __asm__("FUN_089f5f40");
int iom_graph_set_window(int fd, void *window) __asm__("FUN_089f5fc0");
int iom_graph_get_window(int fd, void *window) __asm__("FUN_089f6000");
int iom_graph_set_mode(int fd, int mode) __asm__("FUN_089f6040");
int iom_graph_get_mode(int fd, int *mode) __asm__("FUN_089f6080");
int iom_graph_set_url(int fd, const char *url) __asm__("FUN_089f60c0");
int iom_graph_set_language(int fd, const char *language) __asm__("FUN_089f6120");
int iom_graph_set_param(int fd, const char *name, const void *value, int size) __asm__("FUN_089f6180");
int iom_graph_get_param(int fd, const char *name, void *value, int size) __asm__("FUN_089f6240");
int iom_graph_caps(int fd, void *caps) __asm__("FUN_089f6300");
int iom_stream_caps(int fd, int stream, void *caps) __asm__("FUN_089f6340");
int iom_graph_formats(int fd, void *formats) __asm__("FUN_089f6380");
int iom_stream_format(int fd, int stream, void *format) __asm__("FUN_089f63c0");
int iom_graph_counters(int fd, void *counters) __asm__("FUN_089f6400");
int iom_stream_select(int fd, int type, int stream) __asm__("FUN_089f6440");
int iom_stream_enable(int fd, int type, int stream) __asm__("FUN_089f6480");
int iom_stream_disable(int fd, int type, int stream) __asm__("FUN_089f64c0");
int iom_graph_set_config(int fd, void *config) __asm__("FUN_089f6500");
int iom_graph_get_config(int fd, void *config) __asm__("FUN_089f6540");
int iom_graph_read(int fd, void *data, unsigned size) __asm__("FUN_089f6580");
int iom_graph_write(int fd, void *data, unsigned size) __asm__("FUN_089f65e0");
int iom_graph_transact(int fd, const void *send, int slen, void *recv, int rlen) __asm__("FUN_089f6620");
void iom_buffer_free(iom_buffer_t *buf) __asm__("FUN_089f66a0");
int iom_graph_times(int fd, long long *start, long long *end) __asm__("FUN_089f6940");
int iom_graph_state(int fd, int *state) __asm__("FUN_089f69a0");
int iom_graph_set_flags(int fd, int set, int clear) __asm__("FUN_089f69e0");


#endif
