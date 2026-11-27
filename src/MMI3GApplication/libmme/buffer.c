/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

void *mme_buf_alloc(unsigned size)
{
    unsigned *p;
    size = (size + 8 + 0xfff) & ~0xfff;
    if ((p = malloc(size)) == 0)
        return 0;
    *p = size - 8;
    return p;
}

void mme_buf_free(void *data)
{
    if (data != 0)
        free((char *)data - 8);
}

struct stat {
    uint64_t st_ino;
    unsigned st_size;
    unsigned st_size_hi;
    int pad[14];
};

int fstat(int b, struct stat *st) __asm__("FUN_0804a7d4");
int read(int b, void *buf, unsigned n) __asm__("FUN_0804af98");

int mme_getphoto(mme_hdl_t *hdl, int a, int b, void **data, unsigned *len)
{
    struct {
        int file;
        int b;
        int pad;
        unsigned size;
            int pad2[2];
    } msg;
    iov_t iov[3];
    struct stat st;
    unsigned *p;
    unsigned *mine;
    unsigned *old;
    int n, left;
    unsigned size;
    if (data == 0) {
        errno = 22;
        return -1;
    }
    mine = 0;
    old = 0;
    if ((p = *data) != 0) {
        p -= 2;
        old = p;
    } else {
        size = 0xfff8;
    again:
        if ((p = mme_buf_alloc(size)) == 0)
            return 0;
        mine = p;
    }
    msg.file = a;
    msg.b = b;
    msg.size = *p;
    SETIOV(&iov[0], &msg, 16);
    SETIOV(&iov[1], &msg, 16);
    SETIOV(&iov[2], p + 2, *p);
    mme_timeout_arm(hdl);
    if ((n = devctlv(hdl->fd, 0xc0180510, 1, 2, iov, iov + 1, 0)) != 0) {
        errno = n;
        goto fail;
    }
    if (*p < msg.size) {
        if (mine)
            free(mine);
        size = msg.size;
        goto again;
    }
    if (msg.file == 0) {
        if (mine && old)
            free(old);
        *data = p + 2;
        *len = msg.size;
        return 0;
    }
    if ((b = open((char *)(p + 2), 0)) == -1)
        goto fail;
    if (fstat(b, &st) == -1)
        goto fail_close;
    if (*p < st.st_size) {
        if (mine) {
            free(mine);
            mine = 0;
        }
        if ((p = mme_buf_alloc(st.st_size)) == 0)
            goto fail_close;
        mine = p;
    }
    a = 0;
    for (left = st.st_size; left > 0; left -= n, a += n) {
        mme_timeout_arm(hdl);
        if ((n = read(b, (char *)(p + 2) + a, left)) == -1) {
            mme_timeout_check(hdl);
            goto fail_close;
        }
        if (n == 0)
            break;
    }
    if (mine && old)
        free(old);
    *data = p + 2;
    *len = a;
    close(b);
    return 0;
fail_close:
    close(b);
fail:
    if (mine)
        free(mine);
    return -1;
}
