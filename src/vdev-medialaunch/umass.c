#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <process.h>
#include <spawn.h>
#include <unistd.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include "vdev-medialaunch.h"

static void run_autorun(char *path)
{
    char file[50];

    memset(file, 0, 50);
    snprintf(file, 50, "%s/autorun", path);
    if (access(file, X_OK) == 0) {
        if (spawnle(P_NOWAITO, file, "autorun", NULL, NULL) == -1)
            ml_log(0x8000, 1, 2, "%s - spawnle() failed. Reason: %s ", progname, strerror(errno));
    } else {
        ml_log(0x8000, 1, 3, "%s: No file found or NO execute permission for file. <%s>", progname, file);
    }
}

static int mount_partition(struct ml_dev *dev, int lun, char *part, char *type, char *opts)
{
    char src[50];
    char path[50];
    int ret = 0;
    int flags = ml_attr.ctrl.mount_flags & 0x10 ? 0 : _MOUNT_READONLY;
    int retries = 5;
    int wait = 1000;
    int left;

    memset(path, 0, 50);
    memset(src, 0, 50);
    sprintf(src, "/dev/umass/%s%s%d%d%d%s", ml_state.prefix, strcmp(type, "cd") == 0 ? "cd" : "", dev->devno,
            dev->iface, lun, part);
    sprintf(path, "/mnt/umass%d%d%d%s", dev->devno, dev->iface, lun, strcmp(type, "cd") == 0 ? "tcd" : part);
    if (access(src, F_OK) == 0) {
        do {
            if (mount(src, path, flags, type, opts, opts ? -1 : 0) == -1) {
                ret = errno;
                ml_log(0x8000, 1, 1, "%s: mount( %s, %s, %d, %s, %s) failed! <ERROR:%d:%s>", progname, src, path,
                       flags, type, opts ? opts : "NULL", ret, strerror(ret));
                if (ret == EIO) {
                    left = wait;
                    while (left = delay(left), left != 0)
                        ;
                }
            } else {
                ret = 0;
            }
        } while (--retries != 0 && ret == EIO && strcmp(type, "cd") == 0);
        if (access(path, R_OK | W_OK) == 0) {
            if ((ret = add_mount(dev, lun, part, src, path, 1)) != 0)
                ml_log(0x8000, 1, 2, "%s: Failed to add mount: <%s>", progname, strerror(ret));
            if (ml_state.flags & 8)
                run_autorun(path);
            ml_log(0x8000, 1, 4, "MOUNTED READ-WRITE: %s\n", path);
        } else if (access(path, R_OK) == 0) {
            if ((ret = add_mount(dev, lun, part, src, path, 2)) != 0)
                ml_log(0x8000, 1, 2, "%s: Failed to add mount: <%s>", progname, strerror(ret));
            if (ml_state.flags & 8)
                run_autorun(path);
            ml_log(0x8000, 1, 4, "%s: MOUNTED READONLY: %s\n", progname, path);
        } else {
            report_event(0, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 4, dev->busno, dev->devno);
            ml_log(0x8000, 1, 4, "%s: Possible corrupt filesystem : %s\n", progname, path);
            ret = 0;
        }
    } else {
        ret = ENOENT;
    }
    return ret;
}

int add_mount(struct ml_dev *dev, int flags, const char *type, const char *src, const char *path, int mode)
{
    struct ml_mnt *m;

    if ((m = calloc(1, sizeof(*m))) == NULL)
        return ENOMEM;
    m->flags = flags;
    if (type != NULL)
        strncpy(m->type, type, 10);
    if (src != NULL)
        strncpy(m->dev, src, 64);
    if (path != NULL)
        strncpy(m->path, path, 64);
    m->mode = mode;
    TAILQ_INSERT_TAIL(&dev->mounts, m, link);
    return 0;
}

void remove_mounts(struct ml_dev *dev)
{
    struct ml_mnt *m;

    TAILQ_FOREACH(m, &dev->mounts, link) {
        if (!(dev->flags & 0x10) && m->mode != 0 && m->dev != NULL)
            unmount_path(m->dev);
    }
}

struct ml_dev *find_device(usbd_device_instance_t *inst)
{
    struct ml_dev *dev;

    TAILQ_FOREACH(dev, &ml_state.devs, link) {
        if (inst->path == dev->busno && inst->devno == dev->devno)
            break;
    }
    return dev;
}

static int lun_has_partitions(struct ml_dev *dev, int lun)
{
    char path[50];
    int i;

    for (i = 0; i <= 144; i++) {
        sprintf(path, "/dev/umass/%s%d%d%dt%d", ml_state.prefix, dev->devno, dev->iface, lun, i);
        if (access(path, R_OK) == 0)
            return 1;
    }
    return 0;
}

static int has_bad_partitions(struct ml_dev *dev)
{
    char path[50];
    unsigned lun;
    int i;

    memset(path, 0, 50);
    for (lun = 0; lun < ml_state.max_luns; lun++) {
        for (i = 0; bad_parts[i] != NULL; i++) {
            sprintf(path, "/dev/umass/%s%d%d%d%s", ml_state.prefix, dev->devno, dev->iface, lun, bad_parts[i]);
            if (access(path, F_OK) == 0)
                return 1;
        }
    }
    return 0;
}

static int umass_mount(struct ml_dev *dev)
{
    struct stat64 st;
    char path[50];
    char cd[50];
    char buf[50];
    struct {
        char *dos;
        char *qnx;
    } opts;
    int retries = 10;
    int wait = 1000;
    int mounted = -1;
    unsigned lun;
    int i;
    int rc = 0;
    struct ml_cfg *cfg = dev->cfg;
    int left;

    memset(buf, 0, 50);
    sprintf(path, "/dev/umass/%s%d%d0", ml_state.prefix, dev->devno, dev->iface);
    sprintf(cd, "/dev/umass/%scd%d%d0", ml_state.prefix, dev->devno, dev->iface);
    do {
        left = wait;
        while (left = delay(left), left != 0)
            ;
    } while (stat64(path, &st) == -1 && stat64(cd, &st) == -1 && --retries != 0);
    if (retries == 0) {
        ml_log(0x8000, 1, 1, "%s - Unable to stat device entry: %s", progname, strerror(errno));
        return ENOENT;
    }
    opts.dos = drvopts != NULL && drvopts->dos.set == 1 ? drvopts->dos.args
               : cfg->dos != NULL ? spaces_to_commas(cfg->dos) : "sfn=lower";
    opts.qnx = drvopts != NULL && drvopts->qnx.set == 1 ? drvopts->qnx.args
               : cfg->qnx4 != NULL ? spaces_to_commas(cfg->qnx4) : NULL;
    for (lun = 0; lun < ml_state.max_luns; lun++) {
        sprintf(path, "/dev/umass/%s%d%d%d", ml_state.prefix, dev->devno, dev->iface, lun);
        sprintf(cd, "/dev/umass/%scd%d%d%d", ml_state.prefix, dev->devno, dev->iface, lun);
        mounted = -1;
        if (access(path, F_OK) == 0) {
            mounted = 0;
            retries = 10;
            do {
                if ((rc = mount(path, "/", _MOUNT_ENUMERATE, "", NULL, 0)) == -1) {
                    left = wait;
                    while (left = delay(left), left != 0)
                        ;
                }
            } while (rc == -1 && --retries > 0);
            if (lun_has_partitions(dev, lun) == 0) {
                if (mount_partition(dev, lun, "", "dos", opts.dos) == 0)
                    mounted++;
            } else {
                for (i = 0; dos_parts[i] != NULL; i++) {
                    if (mount_partition(dev, lun, dos_parts[i], "dos", opts.dos) == 0)
                        mounted++;
                }
                for (i = 0; qnx_parts[i] != NULL; i++) {
                    if (mount_partition(dev, lun, qnx_parts[i], "qnx4", opts.qnx) == 0)
                        mounted++;
                }
                for (i = 0; dos_hidden_parts[i] != NULL; i++) {
                    if (mount_partition(dev, lun, dos_hidden_parts[i], "dos", opts.dos) == 0)
                        mounted++;
                }
            }
        }
        if (access(cd, F_OK) == 0) {
            mounted = 0;
            if (mount_partition(dev, lun, "", "cd", NULL) == 0)
                mounted++;
        }
        if (mounted == 0)
            dev->unit++;
        if (mounted == 0 || has_bad_partitions(dev))
            report_event(0, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 5, dev->busno, dev->devno);
    }
    return 0;
}

int umass_start_driver(struct ml_dev *dev)
{
    char *argv[20];
    char args[50];
    char buf[50];
    char disk[50];
    char cd[50];
    int argc = 0;
    pid_t pid;
    int ret = 0;
    struct ml_cfg *cfg = NULL;
    struct inheritance inherit;

    memset(buf, 0, 50);
    memset(disk, 0, 50);
    memset(cd, 0, 50);
    memset(&inherit, 0, sizeof(inherit));
    inherit.flags = SPAWN_SEARCH_PATH;
    ml_log(0x8000, 1, 4, "Starting devb-umass driver - Vendor 0x%x ( %s ) - Device 0x%x (%s)", dev->vid,
           dev->manufacturer ? dev->manufacturer : "", dev->did, dev->product ? dev->product : "");
    sprintf(disk, "name=%s%d%d", ml_state.prefix, dev->devno, dev->iface);
    sprintf(cd, "name=%scd%d%d", ml_state.prefix, dev->devno, dev->iface);
    if (dev->cfg != NULL) {
        cfg = dev->cfg;
        argv[argc++] = cfg->driver;
        argv[argc++] = "cam";
        if (cfg->cam != NULL)
            argv[argc++] = spaces_to_commas(cfg->cam);
        else if (drvopts != NULL && drvopts->cam.set == 1)
            argv[argc++] = drvopts->cam.args;
        else
            argv[argc++] = "verbose,retries=3:0:0:0";
        argv[argc++] = "blk";
        if (cfg->blk != NULL)
            argv[argc++] = spaces_to_commas(cfg->blk);
        else if (drvopts != NULL && drvopts->blk.set)
            argv[argc++] = drvopts->blk.args;
        else
            argv[argc++] = "normv,noexec,cache=128k,auto=none,commit=high,delwri=0,devdir=/dev/umass";
        argv[argc++] = "cdrom";
        if (cfg->cd != NULL)
            argv[argc++] = spaces_to_commas(cfg->cd);
        else if (drvopts != NULL && drvopts->cd.set == 1)
            argv[argc++] = drvopts->cd.args;
        else
            argv[argc++] = cd;
        argv[argc++] = "disk";
        if (cfg->disk != NULL)
            argv[argc++] = spaces_to_commas(cfg->disk);
        else if (drvopts != NULL && drvopts->disk.set == 1)
            argv[argc++] = drvopts->disk.args;
        else
            argv[argc++] = disk;
        argv[argc++] = "umass";
        if (drvopts != NULL && drvopts->umass.set == 1) {
            argv[argc++] = drvopts->umass.args;
        } else {
            sprintf(args, "ign_remove,vid=0x%x,did=0x%x,busno=%d,devno=%d%s%s", dev->vid, dev->did, dev->busno,
                    dev->devno, cfg->umass ? "," : "", cfg->umass ? cfg->umass : "");
            argv[argc++] = args;
        }
        argv[argc] = NULL;
        if ((pid = spawn(argv[0], 0, NULL, &inherit, argv, NULL)) != -1) {
            dev->pid = pid;
            ml_attr.umass_free--;
            dev->flags |= 0x40;
            if (!(ml_state.flags & 1)) {
                if (cfg != NULL && cfg->mount != NULL) {
                } else if (umass_mount(dev) != 0) {
                    report_event(16, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 3, dev->busno, dev->devno);
                    ml_log(0x8000, 1, 4, "%s - Driver didn't create device entry", progname);
                }
            } else {
                report_event(17, 1, dev, 0, "ADD_USB_MSD_NO_AUTOMOUNT", dev->busno, dev->devno);
                ml_log(0x8000, 5, 4, "%s - Device not mounted as NO_AUTOMOUNT flag is set", progname);
            }
        } else {
            ret = errno;
            ml_log(0x8000, 1, 1, "%s - spawn() failed. Reason: %s ", progname, strerror(ret));
            report_event(16, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 7, dev->busno, dev->devno);
        }
    } else {
        ml_log(0x8000, 1, 4, "%s - no entry for MSD in config file", progname);
        ret = EINVAL;
        report_event(16, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 7, dev->busno, dev->devno);
    }
    return ret;
}
