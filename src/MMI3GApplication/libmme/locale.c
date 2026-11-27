/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

int mme_shutdown(mme_hdl_t *hdl)
{
    struct {
        struct mme_msg_hdr hdr;
    } msg;
    MME_HDR(msg.hdr, 29, sizeof(msg));
    mme_timeout_arm(hdl);
    if (MsgSend(hdl->fd, &msg, sizeof(msg), 0, 0) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_setlocale(mme_hdl_t *hdl, const char *locale)
{
    char buf[6];
    if (locale == 0) {
        errno = 22;
        return -1;
    }
    strncpy(buf, locale, 5);
    buf[5] = 0;
    mme_timeout_arm(hdl);
    if (_devctl(hdl->fd, 0xc0060543, buf, sizeof(buf), 1) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_getlocale(mme_hdl_t *hdl, char *locale)
{
    char buf[6];
    mme_timeout_arm(hdl);
    if (_devctl(hdl->fd, 0xc0060544, buf, sizeof(buf), 1) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    strcpy(locale, buf);
    return 0;
}

int mme_media_set_def_lang(mme_hdl_t *hdl, const char *lang)
{
    char buf[6];
    if (lang == 0) {
        errno = 22;
        return -1;
    }
    strncpy(buf, lang, 5);
    buf[5] = 0;
    mme_timeout_arm(hdl);
    if (_devctl(hdl->fd, 0xc0060546, buf, sizeof(buf), 1) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    return 0;
}

int mme_media_get_def_lang(mme_hdl_t *hdl, char *lang)
{
    char buf[6];
    mme_timeout_arm(hdl);
    if (_devctl(hdl->fd, 0xc0060547, buf, sizeof(buf), 1) == -1) {
        mme_timeout_check(hdl);
        return -1;
    }
    strcpy(lang, buf);
    return 0;
}
