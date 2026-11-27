#include "pal.h"

#define NULL ((void *)0)

#define EBADF 9
#define ESRCH 3
#define O_RDWR 2
#define DCMD_SSS_GET_REMAINING 0x40040501

#define SSS_MAGIC 0x01020304
#define SSS_NO_FD (-2)

#define SSS_OK 0
#define SSS_ERR_HANDLE 1
#define SSS_ERR_OPEN 4
#define SSS_ERR_DEVICE 5
#define SSS_ERR_WRITE 7
#define SSS_ERR_READ 8
#define SSS_ERR_NOT_OPEN 10
#define SSS_ERR_PARAM 11

int *__get_errno_ptr(void);
#define errno (*__get_errno_ptr())
int open(const char *path, int oflag, ...);
int close(int fd);
int read(int fd, void *buf, unsigned int nbytes);
int write(int fd, const void *buf, unsigned int nbytes);
int devctl(int fd, int dcmd, void *data, unsigned int nbytes, int *info);

typedef struct {
    unsigned int magic;
    int fd;
    void *buffer;
    int reserved1;
    int reserved2;
    int error;
    StarRec_PAL_Mutex read_mutex;
    StarRec_PAL_Mutex write_mutex;
} SSS;

int sss_close(void *handle)
{
    int ret = SSS_OK;
    SSS *sss = handle;
    int err;

    if (sss == NULL || sss->magic != SSS_MAGIC) {
        ret = SSS_ERR_HANDLE;
    } else {
        if (sss->write_mutex != NULL && StarRec_PAL_MutexWait(sss->write_mutex) != 0)
            ret = SSS_ERR_DEVICE;

        sss->magic = 0;
        if (sss->fd != SSS_NO_FD) {
            if (close(sss->fd) == -1 && (err = errno) != EBADF && err != ESRCH) {
                sss->error = SSS_ERR_DEVICE;
                ret = SSS_ERR_DEVICE;
            } else {
                sss->fd = SSS_NO_FD;
            }
        } else {
            ret = SSS_ERR_DEVICE;
        }

        if (sss->read_mutex != NULL && StarRec_PAL_MutexWait(sss->read_mutex) != 0)
            ret = SSS_ERR_DEVICE;
        if (sss->buffer != NULL) {
            internStarRec_PAL_free(sss->buffer);
            sss->buffer = NULL;
        }
        if (sss->write_mutex != NULL && StarRec_PAL_MutexDeInit(&sss->write_mutex) != 0)
            ret = SSS_ERR_DEVICE;
        if (sss->read_mutex != NULL && StarRec_PAL_MutexDeInit(&sss->read_mutex) != 0)
            ret = SSS_ERR_DEVICE;

        internStarRec_PAL_free(sss);
    }
    return ret == SSS_OK;
}

void *sss_open(const char *path, int mode)
{
    int ret = SSS_OK;
    SSS *sss = NULL;
    void *mem;

    if (mode == 0) {
        mem = internStarRec_PAL_calloc(1, sizeof *sss);
        if (mem != NULL) {
            sss = mem;
            sss->magic = SSS_MAGIC;
            sss->fd = SSS_NO_FD;
            sss->buffer = NULL;
            sss->reserved1 = 0;
            sss->reserved2 = 0;
            sss->read_mutex = NULL;
            sss->write_mutex = NULL;

            if (StarRec_PAL_MutexInit(&sss->read_mutex) != 0 || StarRec_PAL_MutexInit(&sss->write_mutex) != 0) {
                ret = SSS_ERR_DEVICE;
            } else {
                sss->fd = open(path, O_RDWR);
                if (sss->fd == -1) {
                    sss->fd = SSS_NO_FD;
                    sss->error = SSS_ERR_OPEN;
                    ret = SSS_ERR_DEVICE;
                } else {
                    sss->error = ret;
                }
            }

            if (ret != SSS_OK) {
                sss_close(sss);
                sss = NULL;
            }
        }
    }
    return sss;
}

int sss_write(void *handle, const void *data, unsigned int size)
{
    int written = 0;
    SSS *sss = handle;
    int err;

    if (sss != NULL && sss->magic == SSS_MAGIC) {
        if (data == NULL || size == 0) {
            sss->error = SSS_ERR_PARAM;
        } else if (StarRec_PAL_MutexWait(sss->write_mutex) == 0) {
            if (sss->magic == SSS_MAGIC) {
                sss->error = SSS_OK;
                if (sss->fd == SSS_NO_FD) {
                    sss->error = SSS_ERR_NOT_OPEN;
                } else {
                    written = write(sss->fd, data, size);
                    if (written == -1) {
                        err = errno;
                        if (err == EBADF)
                            sss->error = SSS_ERR_DEVICE;
                        else if (err == ESRCH)
                            sss->error = SSS_ERR_DEVICE;
                        else
                            sss->error = SSS_ERR_WRITE;
                        written = 0;
                    }
                }
            }
            StarRec_PAL_MutexSignal(sss->write_mutex);
        }
    }
    return written;
}

int sss_read(void *handle, void *data, unsigned int size, unsigned int *total)
{
    int nread = 0;
    SSS *sss = handle;
    int err;

    if (sss != NULL && sss->magic == SSS_MAGIC) {
        if (data == NULL || size == 0 || total == NULL) {
            sss->error = SSS_ERR_PARAM;
        } else if (StarRec_PAL_MutexWait(sss->read_mutex) == 0) {
            if (sss->magic == SSS_MAGIC) {
                register char *buf __asm__("r8") = data;

                *total = 0;
                sss->error = SSS_OK;
                nread = read(sss->fd, buf, size);
                if (nread == -1) {
                    err = errno;
                    if (err == EBADF)
                        sss->error = SSS_ERR_DEVICE;
                    else if (err == ESRCH)
                        sss->error = SSS_ERR_DEVICE;
                    else
                        sss->error = SSS_ERR_READ;
                    nread = 0;
                } else {
                    if (size == nread && buf[nread - 1] != '\0'
                        && devctl(sss->fd, DCMD_SSS_GET_REMAINING, total, sizeof *total, NULL) == -1) {
                        err = errno;
                        if (err == EBADF)
                            sss->error = SSS_ERR_DEVICE;
                        else if (err == ESRCH)
                            sss->error = SSS_ERR_DEVICE;
                        else
                            sss->error = SSS_ERR_READ;
                        *total = 0;
                        nread = 0;
                    }
                    *total += nread;
                }
            }
            StarRec_PAL_MutexSignal(sss->read_mutex);
        }
    }
    return nread;
}

int sss_errorno(void *handle, int *error)
{
    int ret = SSS_OK;
    SSS *sss = handle;

    if (sss == NULL || sss->magic != SSS_MAGIC) {
        ret = SSS_ERR_HANDLE;
    } else if (error == NULL) {
        ret = SSS_ERR_DEVICE;
    } else {
        *error = sss->error;
        sss->error = ret;
    }
    return ret == SSS_OK;
}
