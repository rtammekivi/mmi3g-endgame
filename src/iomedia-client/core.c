#include "iomedia.h"

__SRCVERSION("core.c $Rev: 153156 $");

struct track_part {
    uint8_t offset;
    uint8_t len;
    uint16_t index;
};

struct track_msg {
    uint64_t trkid;
    uint32_t bufsize;
    uint16_t partmask;
    uint16_t strmask;
    uint16_t partlen[IOM_TRACK_NPARTS];
};

struct resource_hdr {
    uint32_t namelen;
    uint32_t datalen;
};

struct metadata_hdr {
    uint16_t year;
    uint8_t track;
    uint8_t disc;
    uint16_t bitrate;
    uint16_t duration;
};

static int sendiov(int fd, int dcmd, int nparts, const iov_t *iov)
{
    int err, sparts = 0, rparts = 0;

    if (dcmd & DEVDIR_FROM)
        rparts = nparts;
    if (dcmd & DEVDIR_TO)
        sparts = nparts;
    if ((err = devctlv(fd, dcmd, sparts, rparts, iov, iov, NULL)) == EOK)
        return 0;
    errno = err;
    return -1;
}

static int sendint32(int fd, int dcmd, int value)
{
    int err;

    if ((err = devctl(fd, dcmd, &value, sizeof value, NULL)) == EOK)
        return 0;
    errno = err;
    return -1;
}

static int senddcmd(int fd, int dcmd)
{
    int err;

    if ((err = devctl(fd, dcmd, NULL, 0, NULL)) == EOK)
        return 0;
    errno = err;
    return -1;
}

static int sendbuf(int fd, int dcmd, void *buf, size_t size)
{
    int err;

    if ((err = devctl(fd, dcmd, buf, size, NULL)) == EOK)
        return 0;
    errno = err;
    return -1;
}

static int sendrcv(int fd, int dcmd, const void *sbuf, size_t ssize, void *rbuf, size_t rsize)
{
    iov_t siov, riov;
    int err;

    SETIOV(&siov, sbuf, ssize);
    SETIOV(&riov, rbuf, rsize);
    if ((err = devctlv(fd, dcmd, 1, 1, &siov, &riov, NULL)) == EOK)
        return 0;
    errno = err;
    return -1;
}

static int openpath(const char *path, unsigned flags)
{
    int fd, fl, err, oflag;

    oflag = (flags & IOM_OPEN_WRONLY) ? O_WRONLY : O_RDWR;
    if (!(flags & IOM_OPEN_EXISTING))
        oflag |= O_CREAT | O_EXCL;
    if ((fd = open(path, oflag, 0626)) < 0)
        return -1;
    if ((fl = fcntl(fd, F_GETFD)) >= 0 && fcntl(fd, F_SETFD, fl | FD_CLOEXEC) >= 0
        && ((flags & IOM_OPEN_NOGRAPHCHECK) || sendint32(fd, DCMD_IOM_CHECK_GRAPH, 1) >= 0))
        return fd;
    err = errno;
    if (!(flags & IOM_OPEN_EXISTING))
        unlink(path);
    close(fd);
    errno = err;
    return -1;
}

int iom_open_ctrlpnt(const char *name, unsigned flags)
{
    char buf[1024];
    int n;

    if (name[0] != '/') {
        n = snprintf(buf, sizeof buf, "/dev/io-media/controls/%s", name);
        if (n < 0)
            return -1;
        if (n >= sizeof buf) {
            errno = ENAMETOOLONG;
            return -1;
        }
        name = buf;
    }
    return openpath(name, flags | IOM_OPEN_EXISTING | IOM_OPEN_NOGRAPHCHECK);
}

int iom_create_graph(const char *type, const char *name, unsigned flags)
{
    static const char devio[] = "/dev/io-media/graphs/";
    char buf[1024];
    int n;

    if (type[0] == '/')
        n = snprintf(buf, sizeof buf, "%s/%s", type, name);
    else
        n = snprintf(buf, sizeof buf, "%s%s/%s", devio, type, name);
    if (n < 0)
        return -1;
    if (n >= sizeof buf) {
        errno = ENAMETOOLONG;
        return -1;
    }
    return openpath(buf, flags);
}

int iom_destroy_graph(int gfd)
{
    return close(gfd);
}

int iom_close_ctrlpnt(int fd)
{
    return close(fd);
}

int iom_get_error_info(int gfd, iom_error_info_t *info)
{
    return sendbuf(gfd, DCMD_IOM_GET_ERROR_INFO, info, sizeof *info);
}

int iom_attach_output_to_graph(int gfd, const char *output)
{
    int err, outid;

    if ((err = devctl(gfd, DCMD_IOM_ATTACH_OUTPUT, (void *)output, strlen(output) + 1, &outid)) == EOK)
        return outid;
    errno = err;
    return -1;
}

int iom_detach_output_from_graph(int gfd, int outid)
{
    return sendint32(gfd, DCMD_IOM_DETACH_OUTPUT, outid);
}

int iom_attach_input(int gfd, const char *url, int64_t userdata)
{
    iov_t iov[2];

    SETIOV(&iov[0], &userdata, sizeof userdata);
    SETIOV(&iov[1], url, strlen(url) + 1);
    return sendiov(gfd, DCMD_IOM_ATTACH_INPUT, 2, iov);
}

int iom_detach_input(int gfd)
{
    return senddcmd(gfd, DCMD_IOM_DETACH_INPUT);
}

int iom_set_output_file(int gfd, const char *path, const char *options)
{
    iov_t iov[2];
    size_t len;

    if (options == NULL) {
        options = "";
        len = 1;
    } else {
        if ((len = strlen(options)) == 0) {
            errno = EINVAL;
            return -1;
        }
        len++;
    }
    SETIOV(&iov[0], path, strlen(path) + 1);
    SETIOV(&iov[1], options, len);
    return sendiov(gfd, DCMD_IOM_SET_OUTPUT_FILE, 2, iov);
}

int iom_set_metadata(int gfd, const iom_metadata_t *md)
{
    iov_t iov[17];
    struct {
        struct metadata_hdr hdr;
        uint8_t nostr;
    } msg;
    const char *s;
    int i;

    msg.hdr.year = md->year;
    msg.hdr.track = md->track;
    msg.hdr.disc = md->disc;
    msg.hdr.bitrate = md->bitrate;
    msg.hdr.duration = md->duration;
    msg.nostr = 0xff;
    SETIOV(&iov[0], &msg.hdr, sizeof msg.hdr);
    for (i = 0; i < 16; i++) {
        if ((s = md->strings[i]) == NULL) {
            SETIOV(&iov[i + 1], &msg.nostr, sizeof msg.nostr);
        } else {
            if (*(const uint8_t *)s == 0xff) {
                errno = EILSEQ;
                return -1;
            }
            SETIOV(&iov[i + 1], s, strlen(s) + 1);
        }
    }
    return sendiov(gfd, DCMD_IOM_SET_METADATA, 17, iov);
}

int iom_play(int gfd)
{
    return senddcmd(gfd, DCMD_IOM_PLAY);
}

int iom_stop(int gfd)
{
    return senddcmd(gfd, DCMD_IOM_STOP);
}

int iom_send_command(int gfd, int command)
{
    return sendint32(gfd, DCMD_IOM_SEND_COMMAND, command);
}

int iom_set_play_speed(int gfd, int speed)
{
    return sendint32(gfd, DCMD_IOM_SET_PLAY_SPEED, speed);
}

int iom_jump_frames(int gfd, int frames)
{
    return sendint32(gfd, DCMD_IOM_JUMP_FRAMES, frames);
}

int iom_set_volume(int gfd, int outid, const void *volume)
{
    iov_t iov[2];

    SETIOV(&iov[0], &outid, sizeof outid);
    SETIOV(&iov[1], volume, 4);
    return sendiov(gfd, DCMD_IOM_SET_VOLUME, 2, iov);
}

int iom_get_volume(int gfd, int outid, void *volume)
{
    iov_t iov[2];

    SETIOV(&iov[0], &outid, sizeof outid);
    SETIOV(&iov[1], volume, 4);
    return sendiov(gfd, DCMD_IOM_GET_VOLUME, 2, iov);
}

int iom_get_time(int gfd, iom_time_t *time)
{
    return sendbuf(gfd, DCMD_IOM_GET_TIME, time, sizeof *time);
}

int iom_seek_time(int gfd, int64_t offset, uint64_t trkid)
{
    struct {
        uint64_t trkid;
        int64_t offset;
    } seek;

    seek.trkid = trkid;
    seek.offset = offset;
    return sendbuf(gfd, DCMD_IOM_SEEK_TIME, &seek, sizeof seek);
}

int iom_seek_title(int gfd, unsigned title, uint64_t trkid)
{
    struct {
        uint64_t trkid;
        uint16_t title;
        uint16_t chapter;
        uint32_t reserved;
    } seek = { trkid, title };

    return sendbuf(gfd, DCMD_IOM_SEEK_TITLE, &seek, sizeof seek);
}

int iom_seek_chapter(int gfd, unsigned title, unsigned chapter, uint64_t trkid)
{
    struct {
        uint64_t trkid;
        uint16_t title;
        uint16_t chapter;
        uint32_t reserved;
    } seek;

    seek.trkid = trkid;
    seek.title = title;
    seek.chapter = chapter;
    return sendbuf(gfd, DCMD_IOM_SEEK_CHAPTER, &seek, sizeof seek);
}

int iom_get_chapter_time(int gfd, iom_time_t *time, iom_chapter_pos_t *chapter)
{
    iom_chapter_time_t ct;
    int ret;

    if ((ret = sendbuf(gfd, DCMD_IOM_GET_CHAPTER_TIME, &ct, sizeof ct)) == 0) {
        if (time != NULL)
            *time = ct.time;
        if (chapter != NULL)
            *chapter = ct.chapter;
    }
    return ret;
}

int iom_get_status(int gfd, iom_status_t *status)
{
    return sendbuf(gfd, DCMD_IOM_GET_STATUS, status, sizeof *status);
}

int iom_get_device_info(int gfd, void *info)
{
    return sendbuf(gfd, DCMD_IOM_GET_DEVICE_INFO, info, 16);
}

int iom_get_title_info(int gfd, unsigned title, iom_title_info_t *info)
{
    struct {
        uint16_t title;
        uint16_t reserved[3];
        iom_title_info_t info;
    } msg = { title };
    int ret;

    if ((ret = sendbuf(gfd, DCMD_IOM_GET_TITLE_INFO, &msg, sizeof msg)) == 0)
        *info = msg.info;
    return ret;
}

int iom_get_chapter_info(int gfd, unsigned title, unsigned chapter, iom_chapter_info_t *info)
{
    struct {
        uint16_t title;
        uint16_t chapter;
        uint32_t reserved;
        iom_chapter_info_t info;
    } msg = { title, chapter };
    int ret;

    if ((ret = sendbuf(gfd, DCMD_IOM_GET_CHAPTER_INFO, &msg, sizeof msg)) == 0)
        *info = msg.info;
    return ret;
}

int iom_set_transition(int gfd, const void *transition)
{
    return sendbuf(gfd, DCMD_IOM_SET_TRANSITION, (void *)transition, 16);
}

int iom_get_transition(int gfd, void *transition)
{
    return sendbuf(gfd, DCMD_IOM_GET_TRANSITION, transition, 16);
}

int iom_set_time_notification(int gfd, unsigned interval)
{
    return sendint32(gfd, DCMD_IOM_SET_TIME_NOTIFICATION, interval);
}

int iom_get_time_notification(int gfd, unsigned *interval)
{
    return sendbuf(gfd, DCMD_IOM_GET_TIME_NOTIFICATION, interval, sizeof *interval);
}

int iom_set_input_device(int gfd, const char *device)
{
    int dcmd = DCMD_IOM_SET_INPUT_DEVICE;

    return sendbuf(gfd, dcmd, (void *)device, strlen(device) + 1);
}

int iom_set_device(int gfd, const char *device)
{
    int dcmd = DCMD_IOM_SET_DEVICE;

    return sendbuf(gfd, dcmd, (void *)device, strlen(device) + 1);
}

int iom_set_resource(int gfd, const char *name, const void *data, size_t size)
{
    iov_t iov[3];
    struct resource_hdr hdr;
    int err;

    hdr.datalen = size;
    hdr.namelen = strlen(name) + 1;
    SETIOV(&iov[0], &hdr, sizeof hdr);
    SETIOV(&iov[1], data, size);
    SETIOV(&iov[2], name, hdr.namelen);
    if ((err = devctlv(gfd, DCMD_IOM_SET_RESOURCE, 3, 0, iov, NULL, NULL)) == EOK)
        return 0;
    errno = err;
    return -1;
}

int iom_get_resource(int gfd, const char *name, void *data, size_t size)
{
    iov_t iov[3];
    struct resource_hdr hdr;
    int err, ret;

    hdr.datalen = size;
    hdr.namelen = strlen(name) + 1;
    SETIOV(&iov[0], &hdr, sizeof hdr);
    SETIOV(&iov[1], name, hdr.namelen);
    SETIOV(&iov[2], data, size);
    if ((err = devctlv(gfd, DCMD_IOM_GET_RESOURCE, 2, 1, &iov[0], &iov[2], &ret)) == EOK)
        return ret;
    errno = err;
    return -1;
}

int iom_get_angle_info(int gfd, void *info)
{
    return sendbuf(gfd, DCMD_IOM_GET_ANGLE_INFO, info, 8);
}

int iom_get_audio_info(int gfd, int index, void *info)
{
    return sendrcv(gfd, DCMD_IOM_GET_AUDIO_INFO, &index, sizeof index, info, 56);
}

int iom_get_dvd_status(int gfd, void *status)
{
    return sendbuf(gfd, DCMD_IOM_GET_DVD_STATUS, status, 80);
}

int iom_get_subtitle_info(int gfd, int index, void *info)
{
    return sendrcv(gfd, DCMD_IOM_GET_SUBTITLE_INFO, &index, sizeof index, info, 104);
}

int iom_get_video_status(int gfd, void *status)
{
    return sendbuf(gfd, DCMD_IOM_GET_VIDEO_STATUS, status, 12);
}

int iom_set_angle(int gfd, int angle, int flags)
{
    struct {
        int angle;
        int flags;
    } msg;

    msg.angle = angle;
    msg.flags = flags;
    return sendbuf(gfd, DCMD_IOM_SET_ANGLE, &msg, sizeof msg);
}

int iom_set_audio(int gfd, int audio, int flags)
{
    struct {
        int audio;
        int flags;
    } msg;

    msg.audio = audio;
    msg.flags = flags;
    return sendbuf(gfd, DCMD_IOM_SET_AUDIO, &msg, sizeof msg);
}

int iom_set_subtitle(int gfd, int subtitle, int flags)
{
    struct {
        int subtitle;
        int flags;
    } msg;

    msg.subtitle = subtitle;
    msg.flags = flags;
    return sendbuf(gfd, DCMD_IOM_SET_SUBTITLE, &msg, sizeof msg);
}

int iom_set_video_properties(int gfd, const void *properties)
{
    return sendbuf(gfd, DCMD_IOM_SET_VIDEO_PROPERTIES, (void *)properties, 52);
}

int iom_get_video_info(int gfd, void *info)
{
    return sendbuf(gfd, DCMD_IOM_GET_VIDEO_INFO, info, 68);
}

int iom_save_state(int gfd, void *state, size_t size)
{
    int err, ret;

    if ((err = devctl(gfd, DCMD_IOM_SAVE_STATE, state, size, &ret)) == EOK)
        return ret;
    errno = err;
    return -1;
}

int iom_restore_state(int gfd, const void *state, size_t size)
{
    return sendbuf(gfd, DCMD_IOM_RESTORE_STATE, (void *)state, size);
}

int iom_ctrlmsg(int gfd, const void *smsg, size_t ssize, void *rmsg, size_t rsize)
{
    iov_t iov[3];
    struct resource_hdr hdr;
    int err, ret;

    hdr.namelen = ssize;
    hdr.datalen = rsize;
    SETIOV(&iov[0], &hdr, sizeof hdr);
    SETIOV(&iov[1], smsg, ssize);
    SETIOV(&iov[2], rmsg, rsize);
    if ((err = devctlv(gfd, DCMD_IOM_CTRLMSG, 2, 1, &iov[0], &iov[2], &ret)) == EOK)
        return ret;
    errno = err;
    return -1;
}

void iom_free_track_info(iom_track_info_t *info)
{
    if (info != NULL) {
        free(info->buf);
        free(info);
    }
}

iom_track_info_t *iom_get_track_info(int gfd, const char *url, iom_track_info_t *reuse)
{
    iom_track_info_t *info;
    static const struct track_part parts[] = {
        { 8, 88, 0 },
        { 12, 64, 1 },
        { 16, 48, 2 },
    };
    struct track_msg req, reply;
    iov_t iov[4];
    iom_track_metadata_t *md;
    char *s, *buf, **field;
    const struct track_part *p;
    const char *str;
    unsigned idx;
    size_t size;
    int err, i;

    if (url == NULL) {
        url = "";
    } else if (*url == '\0') {
        errno = EINVAL;
        return NULL;
    }
    req.strmask = (1 << IOM_TRACK_NSTRINGS) - 1;
    req.partmask = 0;
    for (p = parts; p != parts + sizeof parts / sizeof parts[0]; p++) {
        req.partmask |= 1 << p->index;
        req.partlen[p->index] = p->len;
    }
    if ((info = reuse) == NULL) {
        if ((info = malloc(sizeof *info)) == NULL)
            return NULL;
        if ((info->buf = malloc(1024)) == NULL)
            info->bufsize = 0;
        else
            info->bufsize = 1024;
    }
    SETIOV(&iov[0], &req, sizeof req);
    SETIOV(&iov[1], url, strlen(url) + 1);
    SETIOV(&iov[2], &reply, sizeof reply);
    for (;;) {
        req.bufsize = info->bufsize;
        SETIOV(&iov[3], info->buf, info->bufsize);
        if ((err = devctlv(gfd, DCMD_IOM_GET_TRACK_INFO, 2, 2, &iov[0], &iov[2], NULL)) != EOK) {
            errno = err;
            return NULL;
        }
        if (reply.bufsize > info->bufsize) {
            size = reply.bufsize + reply.bufsize / 4 + 64;
            if ((buf = realloc(info->buf, size)) == NULL) {
                if ((buf = realloc(info->buf, size = reply.bufsize)) == NULL)
                    return NULL;
            }
            info->buf = buf;
            info->bufsize = size;
            continue;
        }
        s = info->buf;
        for (p = parts; p != parts + sizeof parts / sizeof parts[0]; p++) {
            idx = p->index;
            field = (char **)((char *)info + p->offset);
            if (reply.partmask & 1U << idx) {
                *field = s;
                s += reply.partlen[idx];
            } else {
                *field = NULL;
            }
        }
        if (reply.strmask != 0) {
            md = info->metadata;
            for (i = 0; i < IOM_TRACK_NSTRINGS; i++) {
                if (reply.strmask & 1U << i) {
                    str = s;
                    s += strlen(str) + 1;
                } else {
                    str = NULL;
                }
                md->strings[i] = str;
            }
        }
        info->trkid = reply.trkid;
        return info;
    }
}

int iom_get_time_shifting_extents(int gfd, uint64_t *start, uint64_t *end)
{
    iom_time_shifting_extents_t ext;
    int ret;

    if ((ret = sendbuf(gfd, DCMD_IOM_GET_TIME_SHIFTING_EXTENTS, &ext, sizeof ext)) == 0) {
        if (start != NULL)
            *start = ext.start;
        if (end != NULL)
            *end = ext.end;
    }
    return ret;
}

int iom_get_buffering_status(int gfd, unsigned *status)
{
    return sendbuf(gfd, DCMD_IOM_GET_BUFFERING_STATUS, status, sizeof *status);
}

int iom_graph_capabilities(int gfd, unsigned set, unsigned clear)
{
    unsigned msg[2];
    int err, ret;

    if (set & clear) {
        err = EINVAL;
    } else {
        msg[0] = set;
        msg[1] = clear;
        if ((err = devctl(gfd, DCMD_IOM_GRAPH_CAPABILITIES, msg, sizeof msg, &ret)) == EOK)
            return ret;
    }
    errno = err;
    return -1;
}
