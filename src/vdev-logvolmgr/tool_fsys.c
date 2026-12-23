#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <process.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/dcmd_blk.h>
#include <sys/mount.h>
#include <sys/statvfs.h>
#include "lvm.h"
#include "tool.h"

int pathmgr_unlink(const char *path);
int pathmgr_symlink(const char *target, const char *path);

int tool_fsys_check(const char *path)
{
    char cmd[0x401];

    memset(cmd, 0, sizeof(cmd));
    snprintf(cmd, sizeof(cmd) - 1, "chkfsys %s", path);
    return 0;
}

int tool_fsys_remount(const char *device, const char *path, int mode, int flags)
{
    char on[0x100];
    char at[0x100];
    struct statvfs st;
    char *type;
    char *p;
    int ret;
    int err = -1;
    int fd;

    memset(on, 0, sizeof(on));
    memset(at, 0, sizeof(at));
    ret = 0;
    if (realpath(path, at) != NULL) {
        fd = open(at, O_RDONLY);
        if (fd > -1) {
            if (devctl(fd, DCMD_FSYS_MOUNTED_ON, on, sizeof(on) - 1, NULL) == 0 && devctl(fd, DCMD_FSYS_MOUNTED_AT, at, sizeof(at) - 1, NULL) == 0) {
                LVM_TRACE(LVM_LOG_ERROR, 51, "Doing remount of %s->%s, invalidating active file descriptors\n", at, on);
                if (statvfs(at, &st) == 0) {
                    type = st.f_basetype;
                    p = strchr(type, ' ');
                    if (p != NULL)
                        *p = '\0';
                    if (*type == '\0') {
                        LVM_TRACE(LVM_LOG_ERROR, 68, "Defaulting to qnx4 file system.\n");
                        type = "qnx4";
                    }
                    LVM_TRACE(LVM_LOG_ERROR, 72, "Discovered file system type is '%s'\n", type);
                    umount(at, _MOUNT_FORCE);
                    if (mode & 1)
                        err = mount(on, at, _MOUNT_NOATIME | _MOUNT_READONLY, type, "", -1);
                    else
                        err = mount(on, at, _MOUNT_NOATIME, type, "", -1);
                    if (err == -1)
                        LVM_TRACE(LVM_LOG_ERROR, 86, "Error mounting %s to %s\n", on, at);
                } else {
                    LVM_TRACE(LVM_LOG_ERROR, 92, "Could not discover file system type, abort!\n");
                }
            } else {
                LVM_TRACE(LVM_LOG_ERROR, 98, "Could not get mountpoints for %s, error %s!\n", at, strerror(errno));
                ret = -19;
            }
            close(fd);
        } else {
            LVM_TRACE(LVM_LOG_ERROR, 106, "Could not open %s, error %s!\n", at, strerror(errno));
            ret = -28;
        }
    }
    return ret;
}

int tool_fsys_mount(const char *device, const char *path, int mode, int flags)
{
    char cmd[0x800];
    char resolved[0x400];
    char at[0x400];
    struct stat st;
    int retries;
    int readonly;
    int len;
    int ret;
    int fd;

    if (device == NULL)
        LVM_TRACE(LVM_LOG_ERROR, 122, "No source given, would attempt to gather source manually\n");
    else
        LVM_TRACE(LVM_LOG_ERROR, 127, "Source: %s, Target: %s, Mode: %d, Flags: %d\n", device, path, mode, flags);
    if (flags & 1) {
        memset(cmd, 0, sizeof(cmd));
        memset(resolved, 0, sizeof(resolved));
        memset(at, 0, sizeof(at));
        retries = 3;
        if (realpath(path, resolved) == NULL || (fd = open(path, O_RDONLY)) == -1)
            return -1;
        if (devctl(fd, DCMD_FSYS_MOUNTED_AT, at, sizeof(at), NULL) == 0) {
            readonly = mode & 1;
            if (readonly)
                len = snprintf(cmd, sizeof(cmd) - 1, "mount -ur %s", at);
            else
                len = snprintf(cmd, sizeof(cmd) - 1, "mount -uw %s", at);
            LVM_TRACE(LVM_LOG_ERROR, 150, "mount command: [%s]\n", cmd);
            if (len != strlen(cmd)) {
                LVM_TRACE(LVM_LOG_ERROR, 154, "Mount command string too long!\n");
            } else {
                LVM_TRACE(LVM_LOG_ERROR, 158, "Executing remount command: [%s]\n", cmd);
                do {
                    ret = system(cmd);
                    LVM_TRACE(LVM_LOG_ERROR, 164, "mount returns with %d - retries: %d\n", ret, retries);
                    if (ret == 0) {
                        if (readonly) {
                            close(fd);
                            return 0;
                        }
                        ret = eaccess(at, W_OK);
                        LVM_TRACE(LVM_LOG_ERROR, 171, "eaccess returns with %d - retries: %d\n", ret, retries);
                        if (ret == 0) {
                            close(fd);
                            return 0;
                        }
                    }
                    sleep(1);
                    retries--;
                } while (retries > 0);
            }
        }
        if (fd != -1)
            close(fd);
    } else {
        memset(cmd, 0, sizeof(cmd));
        if (stat(device, &st) != 0)
            return -28;
        ret = 0;
        errno = 0;
        if (mode & 1) {
            spawnl(P_WAIT, "/bin/mount", "-r", device, path, NULL);
            snprintf(cmd, sizeof(cmd) - 1, "mount -r %s %s", device, path);
        } else {
            spawnl(P_WAIT, "/bin/mount", "-w", device, path, NULL);
            snprintf(cmd, sizeof(cmd) - 1, "mount -w %s %s", device, path);
        }
        if (ret == 0)
            LVM_TRACE(LVM_LOG_ERROR, 218, "mount command: [%s]\n", cmd);
        if (ret == 0) {
            LVM_TRACE(LVM_LOG_ERROR, 226, "system result: %d, %s\n", ret, strerror(errno));
            return -1;
        }
    }
    return -1;
}

int tool_fsys_dismount(const char *device, const char *path, int mode, int flags)
{
    char cmd[0x800] = { 0 };
    struct stat st;
    int ret = -1;

    if (stat(device, &st) != 0)
        return -28;
    if (mode)
        snprintf(cmd, sizeof(cmd) - 1, "umount -f %s", path);
    else
        snprintf(cmd, sizeof(cmd) - 1, "umount -f %s", path);
    LVM_TRACE(LVM_LOG_ERROR, 271, "umount command: [%s]\n", cmd);
    if (system(cmd) == 0)
        ret = 0;
    if (ret == 0)
        return 0;
    return -1;
}

int tool_fsys_make_perm_symlink(const char *target, const char *path)
{
    int ret;

    ret = symlink(target, path);
    LVM_TRACE(LVM_LOG_ERROR, 294, "Creating permanent symlink from %s to %s\n", target, path);
    if (ret != 0)
        LVM_TRACE(LVM_LOG_ERROR, 298, "failed, errno = %d, errstr = %s\n", errno, strerror(errno));
    return ret;
}

int tool_fsys_destroy_perm_symlink(const char *path)
{
    struct stat st;
    int retries = 4;
    int exists;
    int ret;

    if (path == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 313, "tgt == NULL\n");
        return -1;
    }
    do {
        LVM_TRACE(LVM_LOG_ERROR, 319, "removing symlink %s (retries: %d)\n", path, retries);
        ret = unlink(path);
        if (ret != 0)
            break;
        exists = stat(path, &st) == 0;
        if (exists) {
            LVM_TRACE(LVM_LOG_ERROR, 329, "Link still exists - retrying (%d).\n", retries);
            sleep(1);
        }
        retries--;
    } while (exists && retries > 0);
    if (ret != 0)
        LVM_TRACE(LVM_LOG_ERROR, 343, "failed (%s), errno = %d, errstr = %s\n", path, errno, strerror(errno));
    return ret;
}

int tool_fsys_make_symlink(const char *target, const char *path)
{
    int ret;

    pathmgr_unlink(path);
    LVM_TRACE(LVM_LOG_ERROR, 357, "Creating symlink from %s to %s\n", target, path);
    if (pathmgr_symlink(target, path) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 363, "failed, errno = %d, errstr = %s\n", errno, strerror(errno));
        ret = -1;
    } else {
        ret = 0;
    }
    return ret;
}

int tool_fsys_is_mounted(const char *path, char *target, int size)
{
    int ret = -1;
    char *line;
    char *resolved;
    FILE *fp;
    char *fields[3];

    if (system("mount > /tmp/mount.lst") == 0) {
        line = calloc(0x100, 1);
        resolved = calloc(0x100, 1);
        if (line != NULL && realpath(path, resolved) != NULL) {
            fp = fopen("/tmp/mount.lst", "r");
            if (fp != NULL) {
                while (!feof(fp)) {
                    if (fgets(line, 0xff, fp) != NULL) {
                        char delim[] = " ";
                        fields[0] = strtok(line, delim);
                        fields[1] = strtok(NULL, delim);
                        fields[2] = strtok(NULL, delim);

                        LVM_TRACE(LVM_LOG_INFO, 397, "[%s] on [%s]\n", fields[0], fields[2]);
                        if (strcmp(fields[1], "on") == 0 && strcmp(fields[0], resolved) == 0) {
                            ret = 1;
                            if (target != NULL) {
                                if (size > 0) {
                                    strncpy(target, fields[2], size - 1);
                                    target[size - 1] = '\0';
                                }
                            }
                        }
                    }
                }
            }
        }
        if (line != NULL)
            free(line);
        if (resolved != NULL)
            free(resolved);
    }
    return ret;
}

int tool_fsys_destroy_symlink(const char *path)
{
    int ret;

    if (pathmgr_unlink(path) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 438, "failed (%s), errno = %d, errstr = %s\n", path, errno, strerror(errno));
        ret = -1;
    } else {
        ret = 0;
    }
    return ret;
}
