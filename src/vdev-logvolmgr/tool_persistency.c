#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_env.h"
#include "tool.h"
#include "tool_persistency.h"

int tool_persistency_exists(const char *prefix, const char *name)
{
    char path[0x401];
    int fd;
    int ret = 1;

    memset(path, 0, sizeof(path));
    snprintf(path, sizeof(path) - 1, "%s/%s%s", res_env_get_persistency_dir(), prefix, name);
    lvm_strip_newlines(path);
    if (lvm_has_parent_ref(path))
        return 0;
    fd = open(path, O_RDONLY);
    if (fd >= 0)
        close(fd);
    else
        ret = 0;
    return ret;
}

int tool_persistency_kill_all(const char *prefix)
{
    char cmd[0x405];
    int ret = 0;

    memset(cmd, 0, sizeof(cmd));
    snprintf(cmd, sizeof(cmd) - 1, "rm -rf %s/%s*", res_env_get_persistency_dir(), prefix);
    if (system(cmd) != 0)
        ret = -1;
    return ret;
}

int tool_persistency_kill_file_bag(const char *prefix, const char *text, unsigned long id)
{
    char path[0x401];
    char name[0x401];
    int ret = 0;

    memset(path, 0, sizeof(path));
    memset(name, 0, sizeof(name));
    if (lvm_make_id(text, id, name, sizeof(name) - 1)) {
        snprintf(path, sizeof(path) - 1, "%s/%s%s", res_env_get_persistency_dir(), prefix, name);
        lvm_strip_newlines(path);
        LVM_TRACE(LVM_LOG_ERROR, 83, "killing file bag %s\n", path);
        if (unlink(path) != 0)
            ret = -18;
    }
    return ret;
}

int tool_persistency_get_file_bag(const char *prefix, const char *text, unsigned long id, char *bag, int size)
{
    unsigned char stored;
    char path[0x401];
    char name[0x401];
    unsigned char sum;
    char *p;
    int left;
    int fd;
    int n;
    int i;

    memset(path, 0, sizeof(path));
    memset(name, 0, sizeof(name));
    sum = 0;
    if (bag == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 116, "NULL == bag");
        return -1;
    }
    if (lvm_make_id(text, id, name, sizeof(name) - 1)) {
        snprintf(path, sizeof(path) - 1, "%s/%s%s", res_env_get_persistency_dir(), prefix, name);
        lvm_strip_newlines(path);
        fd = open(path, O_RDONLY);
        if (fd > -1) {
            left = size;
            p = bag;
            do {
                n = read(fd, p, left);
                if (n == 0)
                    break;
                if (n > 0) {
                    left -= n;
                    p += n;
                }
            } while (left != 0 && n >= 0);
            stored = 0;
            p = bag;
            read(fd, &stored, 1);
            close(fd);
            for (i = 0; i < size; i++)
                sum += *p++;
            LVM_TRACE(LVM_LOG_DEBUG, 169, "loaded with checksum %d\n", sum);
            if (left == 0 && stored == sum)
                return 0;
            LVM_TRACE(LVM_LOG_ERROR, 175, "Removing invalid check bag [%s], left %d, bag_chksum %d!\n", path, left, sum);
            unlink(path);
            return -19;
        } else {
            LVM_TRACE(LVM_LOG_DEBUG, 182, "Error, bag file %s does not exist, err = %s\n", path, strerror(errno));
            return -19;
        }
    }
    return -18;
}

int tool_persistency_put_file_bag(const char *prefix, const char *text, unsigned long id, char *bag, int size)
{
    char path[0x401];
    char name[0x401];
    unsigned char sum;
    char *p;
    int left;
    int fd;
    int n;
    int i;

    memset(path, 0, sizeof(path));
    memset(name, 0, sizeof(name));
    sum = 0;
    p = bag;
    if (bag == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 212, "NULL == bag\n");
        return -1;
    }
    for (i = 0; i < size; i++)
        sum += *p++;
    LVM_TRACE(LVM_LOG_DEBUG, 222, "storing with checksum %d\n", sum);
    if (lvm_make_id(text, id, name, sizeof(name) - 1)) {
        mkdir(res_env_get_persistency_dir(), 0700);
        snprintf(path, sizeof(path) - 1, "%s/%s%s", res_env_get_persistency_dir(), prefix, name);
        lvm_strip_newlines(path);
        fd = open(path, O_WRONLY | O_CREAT, 0770);
        if (fd < 0)
            return -19;
        left = size;
        p = bag;
        do {
            n = write(fd, p, left);
            if (n > 0) {
                left -= n;
                p += n;
            }
        } while (left != 0 && n >= 0);
        write(fd, &sum, 1);
        close(fd);
        if (left == 0)
            return 0;
    }
    return -18;
}
