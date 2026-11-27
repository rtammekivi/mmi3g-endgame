/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

void mme_timeout_start(mme_hdl_t *hdl)
{
    hdl->remaining = 0;
    if (hdl->timeout != 0)
        TimerTimeout(0, 80, &hdl->event, &hdl->timeout, &hdl->remaining);
}

int mme_dvd_set_cppm_key(mme_hdl_t *hdl, const char *device, void *key, int size)
{
    mme_timeout_start(hdl);
    return dvd_control_set_cppm_key(device, key, size);
}

int mme_dvd_set_drive_region(mme_hdl_t *hdl, int unused, int region)
{
    int data[4];
    data[2] = region;
    mme_timeout_start(hdl);
    return _devctl(hdl->fd, 0xc010054a, data, sizeof(data), 1);
}

int mme_dvd_set_parental_control(mme_hdl_t *hdl, int unused, const char *country, unsigned char level)
{
    struct {
        short country;
        char level;
        char pad;
    } data;
    if (strlen(country) != 2) {
        errno = 22;
        return -1;
    }
    data.country = country[1] + (country[0] << 8);
    data.level = level;
    data.pad = 0;
    mme_timeout_start(hdl);
    return _devctl(hdl->fd, 0x8004054d, &data, sizeof(data), 1);
}

int mme_play_offset(mme_hdl_t *hdl, unsigned offset, int flags)
{
    struct {
        struct mme_msg_hdr hdr;
        int flags;
        int pad;
        uint64_t offset;
    } msg;
    MME_HDR(msg.hdr, 77, sizeof(msg));
    msg.offset = offset;
    msg.flags = flags;
    mme_timeout_start(hdl);
    return MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0);
}

int dvd_control_set_region(const char *device, char region)
{
    char path[250];
    int rc = -1;
    int fd;
    if (device != 0)
        snprintf(path, sizeof(path), dvd_control_fmt, device);
    fd = control_open(device != 0 ? path : dvd_control_name, 4);
    if (fd >= 0) {
        rc = control_set(fd, dvd_region_code, &region, 1);
        control_close(fd);
    }
    return rc;
}

int dvd_control_set_parental(const char *device, struct dvd_parental *parental)
{
    char path[250];
    int rc = -1;
    int fd;
    if (parental->level < 0 || parental->level > 8)
        errno = 34;
    else {
        if (device != 0)
            snprintf(path, sizeof(path), dvd_control_fmt, device);
        fd = control_open(device != 0 ? path : dvd_control_name, 4);
        if (fd >= 0) {
            rc = control_set(fd, dvd_parental_control, parental, 4);
            control_close(fd);
        }
    }
    return rc;
}

int dvd_control_set_cppm_key(const char *device, void *key, int size)
{
    char path[250];
    int rc = -1;
    int fd;
    if (device != 0)
        snprintf(path, sizeof(path), dvd_control_fmt, device);
    fd = control_open(device != 0 ? path : dvd_control_name, 4);
    if (fd >= 0) {
        rc = control_set(fd, dvd_cppm_crypted_key, key, size);
        if (rc < 0 && errno == 5)
            errno = 22;
        control_close(fd);
    }
    return rc;
}
