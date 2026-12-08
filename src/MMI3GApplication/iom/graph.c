/* asmtree-cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "graph.h"

int iom_graph_attach(int fd, const char *name)
{
    int handle;
    int err;

    if ((err = devctl(fd, DCMD_IOM_ATTACH, (void *)name, strlen(name) + 1, &handle)) == 0)
        return handle;
    errno = err;
    return -1;
}

int iom_graph_detach(int fd, int handle)
{
    return iom_devctl_int(fd, DCMD_IOM_DETACH, handle);
}

int iom_graph_link(int fd, const char *name, long long value)
{
    iov_t iov[2];

    SETIOV(&iov[0], &value, sizeof(value));
    SETIOV(&iov[1], name, strlen(name) + 1);
    return iom_devctl_iov(fd, DCMD_IOM_LINK, 2, iov);
}

int iom_graph_reset(int fd)
{
    return iom_devctl_none(fd, DCMD_IOM_RESET);
}

int iom_graph_alias(int fd, const char *name, const char *alias)
{
    iov_t iov[2];
    int len;

    if (alias == NULL) {
        alias = "";
        len = 1;
    } else {
        if ((len = strlen(alias)) == 0) {
            errno = EINVAL;
            return -1;
        }
        len++;
    }
    SETIOV(&iov[0], name, strlen(name) + 1);
    SETIOV(&iov[1], alias, len);
    return iom_devctl_iov(fd, DCMD_IOM_ALIAS, 2, iov);
}

int iom_graph_create(int fd, const iom_graph_desc_t *desc)
{
    iov_t iov[17];
    struct {
        unsigned short type;
        unsigned char major;
        unsigned char minor;
        unsigned short a;
        unsigned short b;
        unsigned char null;
    } hdr;
    const char *name;
    int i;

    hdr.type = desc->type;
    hdr.major = desc->major;
    hdr.minor = desc->minor;
    hdr.a = desc->a;
    hdr.b = desc->b;
    hdr.null = 0xff;
    SETIOV(&iov[0], &hdr, 8);
    for (i = 0; i < 16; i++) {
        if ((name = desc->names[i]) == NULL) {
            SETIOV(&iov[i + 1], &hdr.null, 1);
        } else {
            if (*(unsigned char *)name == 0xff) {
                errno = EILSEQ;
                return -1;
            }
            SETIOV(&iov[i + 1], name, strlen(name) + 1);
        }
    }
    return iom_devctl_iov(fd, DCMD_IOM_CREATE, 17, iov);
}

int iom_graph_start(int fd)
{
    return iom_devctl_none(fd, DCMD_IOM_START);
}

int iom_graph_stop(int fd)
{
    return iom_devctl_none(fd, DCMD_IOM_STOP);
}

int iom_graph_pause(int fd, int value)
{
    return iom_devctl_int(fd, DCMD_IOM_PAUSE, value);
}

int iom_graph_resume(int fd, int value)
{
    return iom_devctl_int(fd, DCMD_IOM_RESUME, value);
}

int iom_graph_set_speed(int fd, int value)
{
    return iom_devctl_int(fd, DCMD_IOM_SPEED, value);
}

int iom_graph_set_volume(int fd, int channel, int *value)
{
    iov_t iov[2];

    SETIOV(&iov[0], &channel, sizeof(channel));
    SETIOV(&iov[1], value, sizeof(*value));
    return iom_devctl_iov(fd, DCMD_IOM_SET_VOLUME, 2, iov);
}

int iom_graph_get_volume(int fd, int channel, int *value)
{
    iov_t iov[2];

    SETIOV(&iov[0], &channel, sizeof(channel));
    SETIOV(&iov[1], value, sizeof(*value));
    return iom_devctl_iov(fd, DCMD_IOM_GET_VOLUME, 2, iov);
}

int iom_graph_status(int fd, void *status)
{
    return iom_devctl_data(fd, DCMD_IOM_STATUS, status, 32);
}

int iom_graph_seek(int fd, int whence, int flags, long long position)
{
    struct {
        long long position;
        int whence;
        int flags;
    } seek;

    seek.position = position;
    seek.whence = whence;
    seek.flags = flags;
    return iom_devctl_data(fd, DCMD_IOM_SEEK, &seek, sizeof(seek));
}

int iom_track_seek(int fd, unsigned short track, long long position)
{
    struct {
        long long position;
        unsigned short track;
        unsigned short chapter;
        int reserved;
    } seek = { position, track };

    return iom_devctl_data(fd, DCMD_IOM_TRACK_SEEK, &seek, sizeof(seek));
}

int iom_chapter_seek(int fd, unsigned short track, unsigned short chapter, long long position)
{
    struct {
        long long position;
        unsigned short track;
        unsigned short chapter;
        int reserved;
    } seek;

    seek.position = position;
    seek.track = track;
    seek.chapter = chapter;
    return iom_devctl_data(fd, DCMD_IOM_CHAPTER_SEEK, &seek, sizeof(seek));
}

int iom_graph_position(int fd, iom_time_t *time, iom_pos_t *pos)
{
    struct {
        iom_time_t time;
        iom_pos_t pos;
    } reply;
    int rc;

    if ((rc = iom_devctl_data(fd, DCMD_IOM_POSITION, &reply, sizeof(reply))) == 0) {
        if (time != NULL)
            *time = reply.time;
        if (pos != NULL)
            *pos = reply.pos;
    }
    return rc;
}

int iom_graph_duration(int fd, void *duration)
{
    return iom_devctl_data(fd, DCMD_IOM_DURATION, duration, 24);
}

int iom_graph_stream_info(int fd, void *info)
{
    return iom_devctl_data(fd, DCMD_IOM_STREAM_INFO, info, 16);
}

int iom_track_info(int fd, unsigned short track, iom_track_t *info)
{
    struct {
        unsigned short track;
        unsigned short reserved[3];
        iom_track_t info;
    } msg = { track };
    int rc;

    if ((rc = iom_devctl_data(fd, DCMD_IOM_TRACK_INFO, &msg, sizeof(msg))) == 0)
        *info = msg.info;
    return rc;
}

int iom_chapter_info(int fd, unsigned short track, unsigned short chapter, iom_pos_t *info)
{
    struct {
        unsigned short track;
        unsigned short chapter;
        int reserved;
        iom_pos_t info;
    } msg = { track, chapter };
    int rc;

    if ((rc = iom_devctl_data(fd, DCMD_IOM_CHAPTER_INFO, &msg, sizeof(msg))) == 0)
        *info = msg.info;
    return rc;
}

int iom_graph_set_window(int fd, void *window)
{
    return iom_devctl_data(fd, DCMD_IOM_SET_WINDOW, window, 16);
}

int iom_graph_get_window(int fd, void *window)
{
    return iom_devctl_data(fd, DCMD_IOM_GET_WINDOW, window, 16);
}

int iom_graph_set_mode(int fd, int mode)
{
    return iom_devctl_int(fd, DCMD_IOM_SET_MODE, mode);
}

int iom_graph_get_mode(int fd, int *mode)
{
    return iom_devctl_data(fd, DCMD_IOM_GET_MODE, mode, sizeof(*mode));
}

int iom_graph_set_url(int fd, const char *url)
{
    return iom_devctl_data(fd, DCMD_IOM_SET_URL, (void *)url, strlen(url) + 1);
}

int iom_graph_set_language(int fd, const char *language)
{
    return iom_devctl_data(fd, DCMD_IOM_SET_LANGUAGE, (void *)language, strlen(language) + 1);
}

int iom_graph_set_param(int fd, const char *name, const void *value, int size)
{
    struct {
        int namelen;
        int size;
    } hdr;
    iov_t iov[3];
    int err;

    hdr.size = size;
    hdr.namelen = strlen(name) + 1;
    SETIOV(&iov[0], &hdr, sizeof(hdr));
    SETIOV(&iov[1], value, size);
    SETIOV(&iov[2], name, hdr.namelen);
    if ((err = devctlv(fd, DCMD_IOM_SET_PARAM, 3, 0, iov, 0, 0)) == 0)
        return 0;
    errno = err;
    return -1;
}

int iom_graph_get_param(int fd, const char *name, void *value, int size)
{
    struct {
        int namelen;
        int size;
    } hdr;
    iov_t iov[3];
    int info;
    int err;

    hdr.size = size;
    hdr.namelen = strlen(name) + 1;
    SETIOV(&iov[0], &hdr, sizeof(hdr));
    SETIOV(&iov[1], name, hdr.namelen);
    SETIOV(&iov[2], value, size);
    if ((err = devctlv(fd, DCMD_IOM_GET_PARAM, 2, 1, &iov[0], &iov[2], &info)) == 0)
        return info;
    errno = err;
    return -1;
}

int iom_graph_caps(int fd, void *caps)
{
    return iom_devctl_data(fd, DCMD_IOM_CAPS, caps, 8);
}

int iom_stream_caps(int fd, int stream, void *caps)
{
    return iom_devctl_sendrecv(fd, DCMD_IOM_STREAM_CAPS, &stream, sizeof(stream), caps, 56);
}

int iom_graph_formats(int fd, void *formats)
{
    return iom_devctl_data(fd, DCMD_IOM_FORMATS, formats, 80);
}

int iom_stream_format(int fd, int stream, void *format)
{
    return iom_devctl_sendrecv(fd, DCMD_IOM_STREAM_FORMAT, &stream, sizeof(stream), format, 104);
}

int iom_graph_counters(int fd, void *counters)
{
    return iom_devctl_data(fd, DCMD_IOM_COUNTERS, counters, 12);
}

int iom_stream_select(int fd, int type, int stream)
{
    struct {
        int type;
        int stream;
    } sel;

    sel.type = type;
    sel.stream = stream;
    return iom_devctl_data(fd, DCMD_IOM_STREAM_SELECT, &sel, sizeof(sel));
}

int iom_stream_enable(int fd, int type, int stream)
{
    struct {
        int type;
        int stream;
    } sel;

    sel.type = type;
    sel.stream = stream;
    return iom_devctl_data(fd, DCMD_IOM_STREAM_ENABLE, &sel, sizeof(sel));
}

int iom_stream_disable(int fd, int type, int stream)
{
    struct {
        int type;
        int stream;
    } sel;

    sel.type = type;
    sel.stream = stream;
    return iom_devctl_data(fd, DCMD_IOM_STREAM_DISABLE, &sel, sizeof(sel));
}

int iom_graph_set_config(int fd, void *config)
{
    return iom_devctl_data(fd, DCMD_IOM_SET_CONFIG, config, 52);
}

int iom_graph_get_config(int fd, void *config)
{
    return iom_devctl_data(fd, DCMD_IOM_GET_CONFIG, config, 68);
}

int iom_graph_read(int fd, void *data, unsigned size)
{
    int info;
    int err;

    if ((err = devctl(fd, DCMD_IOM_READ, data, size, &info)) == 0)
        return info;
    errno = err;
    return -1;
}

int iom_graph_write(int fd, void *data, unsigned size)
{
    return iom_devctl_data(fd, DCMD_IOM_WRITE, data, size);
}

int iom_graph_transact(int fd, const void *send, int slen, void *recv, int rlen)
{
    struct {
        int slen;
        int rlen;
    } hdr;
    iov_t iov[3];
    int info;
    int err;

    hdr.slen = slen;
    hdr.rlen = rlen;
    SETIOV(&iov[0], &hdr, sizeof(hdr));
    SETIOV(&iov[1], send, slen);
    SETIOV(&iov[2], recv, rlen);
    if ((err = devctlv(fd, DCMD_IOM_TRANSACT, 2, 1, &iov[0], &iov[2], &info)) == 0)
        return info;
    errno = err;
    return -1;
}

void iom_buffer_free(iom_buffer_t *buf)
{
    if (buf != NULL) {
        free(buf->data);
        free(buf);
    }
}

#define DCMD_IOM_QUERY 0xc0300f12

void *malloc(unsigned size);
void *realloc(void *p, unsigned size);

typedef struct {
    long long id;
    unsigned size;
    unsigned short mask;
    unsigned short strmask;
    unsigned short sizes[16];
} iom_query_t;

iom_buffer_t *iom_graph_query(int fd, const char *name, iom_buffer_t *result) __asm__("FUN_089f66e0");

static const struct iom_query_field {
    unsigned char offset;
    unsigned char size;
    unsigned short bit;
} iom_query_fields[] = {
    { 8, 88, 0 },
    { 12, 64, 1 },
    { 16, 48, 2 },
};

iom_buffer_t *iom_graph_query(int fd, const char *name, iom_buffer_t *result)
{
    iom_buffer_t *buf;
    iom_query_t req;
    iom_query_t reply;
    iov_t siov[2];
    iov_t riov[2];
    const struct iom_query_field *f;
    int i;
    char *p, *s, **strings, *data, **field;
    unsigned bit, off;
    unsigned size, grow;
    int err;

    if (name == NULL) {
        name = "";
    } else if (*name == '\0') {
        errno = EINVAL;
        return NULL;
    }
    req.strmask = 63;
    req.mask = 0;
    for (f = iom_query_fields; f != &iom_query_fields[3]; f++) {
        req.mask |= 1 << f->bit;
        req.sizes[f->bit] = f->size;
    }
    if ((buf = result) == NULL) {
        if ((buf = malloc(sizeof(*buf))) == NULL)
            return NULL;
        if ((buf->data = malloc(1024)) == NULL)
            buf->size = 0;
        else
            buf->size = 1024;
    }
    SETIOV(&siov[0], &req, sizeof(req));
    SETIOV(&siov[1], name, strlen(name) + 1);
    SETIOV(&riov[0], &reply, sizeof(reply));
again:
    req.size = buf->size;
    SETIOV(&riov[1], buf->data, buf->size);
    if ((err = devctlv(fd, DCMD_IOM_QUERY, 2, 2, siov, riov, NULL)) != 0) {
        errno = err;
        return NULL;
    }
    if (reply.size > buf->size) {
        grow = reply.size + reply.size / 4;
        size = grow + 64;
        if ((data = realloc(buf->data, size)) == NULL) {
            if ((data = realloc(buf->data, size = reply.size)) == NULL)
                return NULL;
        }
        buf->data = data;
        buf->size = size;
        goto again;
    }
    p = buf->data;
    __asm__ volatile ("" : : "r" (p), "r" (p), "r" (p), "r" (p), "r" (p));
    for (f = iom_query_fields; f != &iom_query_fields[3]; f++) {
        bit = f->bit;
        off = f->offset;
        field = (char **)((char *)buf + off);
        if (reply.mask & 1U << bit) {
            *field = p;
            __asm__ volatile ("" : : "r" (off), "r" (bit), "r" (bit));
            p += reply.sizes[bit];
        } else {
            *field = NULL;
            __asm__ volatile ("" : : "r" (field));
        }
    }
    if (reply.strmask != 0) {
        strings = buf->strings;
        for (i = 0; i < 6; i++) {
            if (reply.strmask & 1U << i) {
                s = p;
                p += strlen(p) + 1;
            } else {
                s = NULL;
            }
            strings[i] = s;
        }
    }
    buf->id = reply.id;
    return buf;
}
