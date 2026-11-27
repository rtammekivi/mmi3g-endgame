/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

struct mme_video_msg {
    struct mme_msg_hdr hdr;
    int cmd;
    int pad;
    uint64_t title;
    int value;
    int rest[19];
};

int mme_audio_get_status(mme_hdl_t *hdl, mme_audio_status_t *status)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[14];
    } msg;
    iov_t iov[3];
    MME_HDR(msg.hdr, 75, sizeof(msg));
    SETIOV(&iov[0], &msg, sizeof(msg.hdr));
    SETIOV(&iov[1], &msg, 0);
    SETIOV(&iov[2], status, sizeof(*status));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 1, iov + 1, 2) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_get_info(mme_hdl_t *hdl, mme_video_info_t *info)
{
    iov_t iov[3];
    struct mme_video_msg msg;
    MME_HDR(msg.hdr, 44, sizeof(msg));
    msg.cmd = 4;
    SETIOV(&iov[0], &msg, 80);
    SETIOV(&iov[1], info, sizeof(*info));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 1, iov + 1, 1) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_set_properties(mme_hdl_t *hdl, mme_video_properties_t *props)
{
    iov_t iov[2];
    struct mme_video_msg msg;
    MME_HDR(msg.hdr, 45, sizeof(msg));
    msg.cmd = 4;
    SETIOV(&iov[0], &msg, 28);
    SETIOV(&iov[1], props, sizeof(*props));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 2, 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_get_status(mme_hdl_t *hdl, mme_video_status_t *status)
{
    iov_t iov[3];
    struct mme_video_msg msg;
    MME_HDR(msg.hdr, 44, sizeof(msg));
    msg.cmd = 3;
    SETIOV(&iov[0], &msg, 80);
    SETIOV(&iov[1], &msg, 0);
    SETIOV(&iov[2], status, sizeof(*status));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 1, iov + 1, 2) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_get_angle_info(mme_hdl_t *hdl, uint64_t title, mme_video_angle_info_t *info)
{
    iov_t iov[3];
    struct mme_video_msg msg;
    MME_HDR(msg.hdr, 44, sizeof(msg));
    msg.cmd = 0;
    SETIOV(&iov[0], &msg, 80);
    SETIOV(&iov[1], &msg, 0);
    SETIOV(&iov[2], info, sizeof(*info));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 1, iov + 1, 2) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_set_angle(mme_hdl_t *hdl, uint64_t title, int angle)
{
    struct mme_video_msg msg;
    MME_HDR(msg.hdr, 45, sizeof(msg));
    msg.cmd = 0;
    msg.title = title;
    msg.value = angle;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_get_audio_info(mme_hdl_t *hdl, uint64_t title, mme_video_audio_info_t *info)
{
    struct mme_video_msg msg;
    iov_t iov[3];
    MME_HDR(msg.hdr, 44, sizeof(msg));
    msg.cmd = 1;
    msg.title = title;
    SETIOV(&iov[0], &msg, 80);
    SETIOV(&iov[1], &msg, 0);
    SETIOV(&iov[2], info, sizeof(*info));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 1, iov + 1, 2) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_set_audio(mme_hdl_t *hdl, uint64_t title, int audio)
{
    struct mme_video_msg msg;
    MME_HDR(msg.hdr, 45, sizeof(msg));
    msg.cmd = 1;
    msg.title = title;
    msg.value = audio;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_get_subtitle_info(mme_hdl_t *hdl, uint64_t title, mme_video_subtitle_info_t *info)
{
    struct mme_video_msg msg;
    iov_t iov[3];
    MME_HDR(msg.hdr, 44, sizeof(msg));
    msg.cmd = 2;
    msg.title = title;
    SETIOV(&iov[0], &msg, 80);
    SETIOV(&iov[1], &msg, 0);
    SETIOV(&iov[2], info, sizeof(*info));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 1, iov + 1, 2) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_video_set_subtitle(mme_hdl_t *hdl, uint64_t title, int subtitle)
{
    struct mme_video_msg msg;
    MME_HDR(msg.hdr, 45, sizeof(msg));
    msg.cmd = 2;
    msg.title = title;
    msg.value = subtitle;
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_dvd_get_status(mme_hdl_t *hdl, mme_dvd_status_t *status)
{
    struct {
        struct mme_msg_hdr hdr;
        int pad[18];
    } msg;
    iov_t iov[3];
    MME_HDR(msg.hdr, 50, sizeof(msg));
    SETIOV(&iov[0], &msg, sizeof(msg.hdr));
    SETIOV(&iov[1], &msg, 0);
    SETIOV(&iov[2], status, sizeof(*status));
    mme_timeout_arm(hdl);
    if (MsgSendv(hdl->fd, iov, 1, iov + 1, 2) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

struct mme_sync_status_msg {
    uint64_t id;
    int count;
    int pad;
};

int mme_sync_get_status(mme_hdl_t *hdl, mme_sync_status_t *entries, int count)
{
    union {
        struct mme_sync_status_msg i;
        int o;
    } data;
    iov_t siov[2];
    iov_t riov[2];
    int parts = 2;
    int rc;
    data.i.id = 0;
    if (entries != 0)
        data.i.count = count;
    else
        data.i.count = 0;
    SETIOV(&siov[0], &data, sizeof(data.i));
    SETIOV(&riov[0], &data, 8);
    if (entries != 0 && count != 0) {
        SETIOV(&siov[1], entries, count * sizeof(*entries));
        SETIOV(&riov[1], entries, count * sizeof(*entries));
    } else
        parts = 1;
    mme_timeout_arm(hdl);
    if ((rc = devctlv(hdl->fd, 0xc0100540, parts, parts, siov, riov, 0)) != 0) {
        errno = rc;
        mme_timeout_check(hdl);
        return -1;
    }
    return data.o;
}

int mme_sync_get_msid_status(mme_hdl_t *hdl, uint64_t id, mme_sync_status_t *entry)
{
    struct mme_sync_status_msg data;
    iov_t siov[2];
    iov_t riov[2];
    int rc;
    if (entry == 0) {
        errno = 22;
        return -1;
    }
    data.id = id;
    data.count = 1;
    SETIOV(&siov[0], &data, sizeof(data));
    SETIOV(&siov[1], entry, sizeof(*entry));
    SETIOV(&riov[0], &data, 8);
    SETIOV(&riov[1], entry, sizeof(*entry));
    mme_timeout_arm(hdl);
    if ((rc = devctlv(hdl->fd, 0xc0100540, 2, 2, siov, riov, 0)) != 0) {
        errno = rc;
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_dvd_get_disc_region(mme_hdl_t *hdl, uint64_t id, unsigned *region)
{
    union {
        struct {
            uint64_t id;
            int pad[2];
        } i;
        unsigned region;
    } data;
    int rc;
    data.i.id = id;
    mme_timeout_arm(hdl);
    rc = _devctl(hdl->fd, 0xc0100549, &data, sizeof(data), 1);
    if (rc != -1) {
        mme_timeout_check(hdl);
        *region = data.region;
    }
    return rc;
}
