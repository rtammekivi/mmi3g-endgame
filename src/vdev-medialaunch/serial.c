#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <spawn.h>
#include "vdev-medialaunch.h"

int serial_unit(void)
{
    char path[50];
    int unit;
    unsigned left;

    unit = 0;
    memset(path, 0, 50);
    if (serial_delay == 0)
        serial_delay = 500;
    left = serial_delay;
    while ((left = delay(left)) != 0)
        ;
    do {
        snprintf(path, 50, "/dev/serusb%d", ++unit);
    } while (access(path, F_OK) == 0);
    ml_log(0x8000, 1, 4, "%s : Unit Number for prolifics driver: %d\n", progname, unit);
    return unit;
}

int serial_start_driver(struct ml_dev *dev)
{
    char *argv[20];
    char path[1024];
    char opts[1024];
    char args[1024];
    int ret;
    pid_t pid;
    int argc;
    int unit;
    struct inheritance inherit;
    struct ml_cfg *cfg;

    ret = 0;
    unit = 0;
    cfg = dev->cfg;
    argc = 0;
    memset(path, 0, 1024);
    memset(opts, 0, 1024);
    memset(args, 0, 1024);
    memset(&inherit, 0, sizeof(inherit));
    inherit.flags = SPAWN_SEARCH_PATH;
    ml_log(0x8000, 1, 4, "Starting %s driver - Vendor 0x%x ( %s ) - Device 0x%x (%s)", cfg->driver, dev->vid,
           dev->manufacturer ? dev->manufacturer : "", dev->did, dev->product ? dev->product : "");
    argv[argc++] = cfg->driver;
    if (drvopts != NULL && drvopts->serial_default == 0) {
        argv[argc++] = drvopts->serial_args;
    } else {
        sprintf(args, "%s", cfg != NULL && cfg->args != NULL ? cfg->args : "");
        argv[argc++] = args;
    }
    argv[argc++] = "-d";
    unit = serial_unit();
    sprintf(opts, "vid=0x%x,did=0x%x,busno=%d,devno=%d,unit=%d,ign_remove", dev->vid, dev->did, dev->busno,
            dev->devno, unit);
    argv[argc++] = opts;
    argv[argc] = NULL;
    if ((pid = spawn(cfg->driver, 0, NULL, &inherit, argv, NULL)) != -1) {
        dev->pid = pid;
        ml_attr.serial_free--;
        sprintf(path, "/dev/serusb%d", unit);
        if ((ret = add_mount(dev, 0, "", cfg->driver, path, 1)) != 0)
            ml_log(0x8000, 1, 2, "%s: Failed to add mount: <%s>", progname, strerror(ret));
    } else {
        ret = errno;
        ml_log(0x8000, 1, 1, "%s - spawn() failed. Reason: %s ", progname, strerror(ret));
        report_event(16, 6, dev, 0, "ADD_USB_SER_IGN_%d_BUS_%d_DEV_%d", 7, dev->busno, dev->devno);
    }
    return ret;
}

int serial_stop_driver(struct ml_dev *dev)
{
    struct ml_client *c;
    struct ml_interest *n;
    int ret;

    LIST_FOREACH(c, &clients, link) {
        LIST_FOREACH(n, &c->interests, link) {
            if (n->dev == dev) {
                if ((ret = add_removal_event(n, dev)) != 0)
                    ml_log(0x8000, 1, 2, "%s: add_removal_event failed! : <%s>", progname, strerror(ret));
            }
        }
    }
    if (!(dev->flags & 0x10)) {
        ml_attr.serial_free++;
        if (dev->pid != 0)
            stop_driver(dev->pid);
    }
    return 0;
}
