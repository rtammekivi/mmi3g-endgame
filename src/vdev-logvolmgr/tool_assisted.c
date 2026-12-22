#include <errno.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_env.h"
#include "tool.h"

#define TOOL_RETRY_DELAY 2000

int tool_assisted_retry(int err, int flags)
{
    if (err == EAGAIN || err == EIO || err == EINTR) {
        if (flags & 1)
            lvm_delay(TOOL_RETRY_DELAY);
        return -1;
    }
    return 0;
}

int tool_assisted_stat_keyword(const char *path, struct stat *st, int retries, const char *keyword)
{
    int ret;
    int err;

    if (st == NULL)
        return -EINVAL;
    if (path == NULL)
        return -EINVAL;
    {
        do {
            ret = stat(path, st);
            err = errno;
            if (ret == 0)
                break;
            if (err == ENOENT)
                sleep(1);
            LVM_TRACE(LVM_LOG_ERROR, 63, "file %s doesn't not seem to be accessible. err = %s, retries %d (keyword='%s')\n",
                      path, strerror(errno), retries, keyword);
        } while (retries-- > 0 && (tool_assisted_retry(err, 1) || errno == ENOENT));
    }
    return ret;
}

int tool_assisted_stat(const char *path, struct stat *st, int retries)
{
    return tool_assisted_stat_keyword(path, st, retries, "NONE");
}

int tool_assisted_fread(int size, void *buf, FILE *fp)
{
    struct timespec start;
    struct timespec now;
    int tries = 2;
    int ret = -1;
    int retries = 5;
    int err;
    int timeout;
    int elapsed;
    int pos;
    int failed;

    if (fp == NULL)
        return -1;
    while (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
        LVM_TRACE(LVM_LOG_ERROR, 96, "Could not obtain timestamp (start, retries %d)\n", tries);
        if (tries <= 0)
            return -1;
        tries--;
    }
    timeout = res_env_get_sync_mode();
    do {
        pos = ftello(fp);
        if (pos >= 0)
            ret = fread(buf, 1, size, fp);
        err = errno;
        failed = ret < 0 || pos < 0;
        if (!failed)
            return ret;
        tries = 2;
        LVM_TRACE(LVM_LOG_ERROR, 119, "Reading from file handle at %p failed with errno = %d (%s) seek(%d), retries: %d\n",
                  fp, errno, strerror(errno), pos, retries);
        while (fseeko(fp, pos, SEEK_SET) != 0) {
            LVM_TRACE(LVM_LOG_ERROR, 124, "Could not restore read position, errno = %d (retry %d)\n", errno, tries);
            if (tries <= 0)
                return -1;
            tries--;
        }
        if (clock_gettime(CLOCK_MONOTONIC, &now) == 0) {
            elapsed = now.tv_sec - start.tv_sec;
            if (elapsed > timeout && timeout != 0) {
                LVM_TRACE(LVM_LOG_ERROR, 140, "Access time of %d seconds exceeded config - premature abort\n", elapsed);
                return ret;
            }
        }
        lvm_delay(TOOL_RETRY_DELAY);
    } while (retries-- > 0 && tool_assisted_retry(err, 1));
    return ret;
}

int tool_assisted_read(int fd, int size, void *buf)
{
    struct timespec start;
    struct timespec now;
    int tries = 2;
    int ret;
    int retries = 5;
    int err;
    int timeout;
    int elapsed;
    off64_t pos;

    if (buf == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 177, "buf == NULL\n");
        return -1;
    }
    while (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
        LVM_TRACE(LVM_LOG_ERROR, 184, "Could not obtain timestamp (start, retries %d)\n", tries);
        if (tries <= 0)
            return -1;
        tries--;
    }
    timeout = res_env_get_sync_mode();
    do {
        pos = lseek64(fd, 0, SEEK_CUR);
        ret = read(fd, buf, size);
        err = errno;
        if (ret >= 0)
            return ret;
        tries = 2;
        LVM_TRACE(LVM_LOG_ERROR, 208, "Reading from file descriptor at %d failed with errno = %d (%s) seek(%d), retries: %d\n",
                  fd, errno, strerror(errno), (int)pos, retries);
        while (lseek64(fd, pos, SEEK_SET) != pos) {
            LVM_TRACE(LVM_LOG_ERROR, 212, "Could not restore read position, errno = %d (retry %d)\n", errno, tries);
            if (tries <= 0)
                return -1;
            tries--;
        }
        if (clock_gettime(CLOCK_MONOTONIC, &now) == 0) {
            elapsed = now.tv_sec - start.tv_sec;
            if (elapsed > timeout && timeout != 0) {
                LVM_TRACE(LVM_LOG_ERROR, 226, "Access time of %d seconds exceeded config - premature abort\n", elapsed);
                return ret;
            }
        }
        lvm_delay(TOOL_RETRY_DELAY);
    } while (retries-- > 0 && tool_assisted_retry(err, 1));
    return ret;
}

char *tool_assisted_fgets(char *buf, int size, FILE *fp)
{
    struct timespec start;
    struct timespec now;
    int tries = 2;
    int retries = 5;
    int timeout;
    int elapsed;
    char *ret;
    int err;
    long pos;

    if (fp == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 258, "fp == NULL\n");
        return NULL;
    }
    if (buf == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 264, "buf == NULL\n");
        return NULL;
    }
    while (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
        LVM_TRACE(LVM_LOG_ERROR, 271, "Could not obtain timestamp (start, retries %d)\n", tries);
        if (tries <= 0)
            return NULL;
        tries--;
    }
    timeout = res_env_get_sync_mode();
    do {
        pos = ftell(fp);
        ret = fgets(buf, size, fp);
        err = errno;
        if (ret != NULL)
            return ret;
        if (!feof(fp)) {
            tries = 2;
            LVM_TRACE(LVM_LOG_ERROR, 296, "Reading from file stream at %p failed with errno = %d (%s)\n",
                      fp, err, strerror(err));
            while (fseek(fp, pos, SEEK_SET) != 0) {
                LVM_TRACE(LVM_LOG_ERROR, 301, "Could not restore read position, errno = %d (retry %d)\n", errno, tries);
                if (tries <= 0)
                    return NULL;
                tries--;
            }
            if (clock_gettime(CLOCK_MONOTONIC, &now) == 0) {
                elapsed = now.tv_sec - start.tv_sec;
                if (elapsed > timeout && timeout != 0) {
                    LVM_TRACE(LVM_LOG_ERROR, 317, "Access time of %d seconds exceeded config - premature abort\n", elapsed);
                    return NULL;
                }
            }
            lvm_delay(TOOL_RETRY_DELAY);
        } else {
            err = 0;
        }
    } while (retries-- > 0 && tool_assisted_retry(err, 1));
    return ret;
}
