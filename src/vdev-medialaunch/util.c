#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/mount.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/slog.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "vdev-medialaunch.h"

char *spaces_to_commas(char *s)
{
    char *start = s;

    while (s != NULL && *s != '\0' && *s != '\n') {
        if (*s == ' ')
            *s = ',';
        s++;
    }
    return start;
}

void unmount_path(char *path)
{
    struct sigevent event;

    SIGEV_UNBLOCK_INIT(&event);
    TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_REPLY, &event, NULL, NULL);
    if (access(path, F_OK) == 0)
        umount(path, _MOUNT_FORCE);
}

void stop_driver(pid_t pid)
{
    union sigval val;
    int wait = 10;
    unsigned left;

    val.sival_int = 1;
    ml_log(0x8000, 5, 4, "Stopping driver process with PID: %d", pid);
    if (kill(pid, SIGTERM) != 0)
        ml_log(0x8000, 5, 3, "%s: Process with PID:%d already dead!", progname, pid);
    left = wait;
    while (left = delay(left), left != 0)
        ;
    if (sigqueue(pid, 0, val) == 0) {
        if (kill(pid, SIGKILL) != 0)
            ml_log(0x8000, 5, 3, "%s: Process with PID:%d already dead!", progname, pid);
    }
    if (waitpid(pid, NULL, WEXITED) == -1)
        ml_log(0x8000, 1, 3, "%s: waitpid error:<%s>", progname, strerror(errno));
}

int check_prerequisites(void)
{
    if (access(ml_attr.usb_path, F_OK) != 0) {
        ml_log(0x8000, 1, 0, "%s: io-usb is not available! :<%s>", progname, strerror(errno));
        ml_attr.usb_ready = 0;
        return -1;
    }
    if (access(ml_attr.net_path, F_OK) != 0) {
        ml_log(0x8000, 1, 4, "%s: io-net is not available! :<%s>", progname, strerror(errno));
        ml_attr.net_ready = 0;
    }
    if (access("/dev/medialauncher", F_OK) == 0) {
        ml_log(0x8000, 1, 0, "%s: Another instance is already running!", progname);
        return -1;
    }
    return 0;
}

void mount_pending_net(void)
{
    struct ml_pending *p;

    ml_attr.net_ready = 1;
    while ((p = TAILQ_FIRST(&ml_attr.pending)) != NULL) {
        if (usb_net_mount(p->dev) == 0)
            ml_log(0x8000, 5, 4, "%s: Mounted network driver in io-net stack!", progname);
        ml_attr.net_pending--;
        TAILQ_REMOVE(&ml_attr.pending, p, link);
        if (p != NULL) {
            free(p);
            p = NULL;
        }
    }
}

int pulse_handler(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    struct sigevent event;

    if (ctp->msg->pulse.code != 0)
        return -1;
    if (access(ml_attr.net_path, F_OK) == 0) {
        mount_pending_net();
        SIGEV_PULSE_INIT(&event, ml_attr.ctrl.chid, -1, 0, 0);
        if (procmgr_event_notify(0, &event) == -1) {
            fprintf(stderr, "procmgr_event_notify( unregister ) failed");
            return 1;
        }
    }
    return 0;
}

void free_device(struct ml_dev *dev)
{
    struct ml_mnt *m;

    if (dev == NULL)
        return;
    if (dev->manufacturer != NULL) {
        free(dev->manufacturer);
        dev->manufacturer = NULL;
    }
    if (dev->product != NULL) {
        free(dev->product);
        dev->product = NULL;
    }
    if (dev->serial != NULL) {
        free(dev->serial);
        dev->serial = NULL;
    }
    while ((m = TAILQ_FIRST(&dev->mounts)) != NULL) {
        TAILQ_REMOVE(&dev->mounts, m, link);
        if (m != NULL) {
            free(m);
            m = NULL;
        }
    }
    if (dev != NULL) {
        free(dev);
        dev = NULL;
    }
}

void free_interest(struct ml_interest *n)
{
    struct ml_mnt *m;

    if (n == NULL)
        return;
    if (n->event != NULL) {
        while ((m = TAILQ_FIRST(&n->event->mounts)) != NULL) {
            TAILQ_REMOVE(&n->event->mounts, m, link);
            if (m != NULL) {
                free(m);
                m = NULL;
            }
        }
        if (n->event != NULL) {
            free(n->event);
            n->event = NULL;
        }
    }
    if (n != NULL) {
        free(n);
        n = NULL;
    }
}

int add_removal_event(struct ml_interest *n, struct ml_dev *dev)
{
    struct ml_event *ev;
    struct ml_mnt *m;
    struct ml_mnt *copy;

    if (dev == NULL || n == NULL)
        return -1;
    if ((ev = calloc(1, sizeof(*ev))) == NULL)
        return ENOMEM;
    ev->bus = 1;
    TAILQ_INIT(&ev->mounts);
    TAILQ_FOREACH(m, &dev->mounts, link) {
        if ((copy = calloc(1, sizeof(*copy))) == NULL)
            return ENOMEM;
        copy->flags = m->flags;
        copy->mode = m->mode;
        strncpy(copy->type, m->type, 10);
        strncpy(copy->dev, m->dev, 64);
        strncpy(copy->path, m->path, 64);
        TAILQ_INSERT_TAIL(&ev->mounts, copy, link);
    }
    ev->flags = dev->flags;
    ev->dev = dev;
    ev->type = dev->type;
    memcpy(&ev->time, &dev->inserted, sizeof(ev->time));
    n->event = ev;
    return 0;
}

int add_interest(struct ml_client *c, void *dev)
{
    struct ml_interest *n;

    if ((n = calloc(1, sizeof(*n))) == NULL)
        return ENOMEM;
    n->dev = dev;
    n->event = NULL;
    TAILQ_INSERT_TAIL(&c->interests, n, link);
    return 0;
}

void report_event(int flags, int type, struct ml_dev *dev, int mode, const char *fmt, ...)
{
    char buf[50];
    int rc;
    va_list ap;

    memset(buf, 0, 50);
    dev->flags |= flags;
    dev->type = type;
    va_start(ap, fmt);
    vsnprintf(buf, 50, fmt, ap);
    va_end(ap);
    if ((rc = add_mount(dev, 0, "", "", buf, mode)) != 0)
        ml_log(0x8000, 1, 2, "%s: add_current_mount(): <%s>", progname, strerror(rc));
}

int ml_log(int code, int severity, unsigned level, const char *fmt, ...)
{
    int ret = 0;
    va_list ap;

    if (level <= ml_state.verbosity) {
        va_start(ap, fmt);
        ret = vslogf(code, severity, fmt, ap);
        va_end(ap);
    }
    return ret;
}

const char *bus_name(int bus)
{
    const char *name;

    switch (bus) {
    case 1:
        name = "USB";
        break;
    case 2:
        name = "SDC";
        break;
    case 3:
        name = "PCD";
        break;
    case 4:
        name = "ATP";
        break;
    default:
        name = "NULL";
        break;
    }
    return name;
}

const char *type_name(int type)
{
    const char *name;

    switch (type) {
    case 1:
        name = "MSD";
        break;
    case 3:
        name = "ETH";
        break;
    case 6:
        name = "SER";
        break;
    case 2:
        name = "HUB";
        break;
    case 8:
        name = "PFS";
        break;
    case 4:
        name = "OPT";
        break;
    default:
        switch (type) {
        case 441:
            name = "MSD";
            break;
        case 450:
            name = "WIR";
            break;
        default:
            name = "NULL";
            break;
        }
        break;
    }
    return name;
}

void process_data(char *buf, struct ml_client *c)
{
    struct ml_class *cls;
    struct ml_class *p;
    int rc;
    int dup = 0;

    if (buf == NULL)
        return;
    if ((cls = calloc(1, sizeof(*cls))) == NULL) {
        ml_log(0x8000, 1, 1, "%s: process_data():calloc():<%s>", progname, strerror(errno));
        return;
    }
    switch (strtol(buf, NULL, 0)) {
    case 0:
        cls->bus = 0;
        cls->type = 0;
        break;
    case 8:
        cls->bus = 1;
        cls->type = 1;
        break;
    case 23:
        cls->bus = 1;
        cls->type = 3;
        break;
    case 24:
        cls->bus = 1;
        cls->type = 6;
        break;
    case 21:
        cls->bus = 1;
        cls->type = 8;
        break;
    case 9:
        cls->bus = 1;
        cls->type = 2;
        break;
    case 666:
        cls->bus = 1;
        cls->type = 7;
        break;
    case 70:
        if (cls != NULL) {
            free(cls);
            cls = NULL;
        }
        cls = NULL;
        if (c != NULL)
            c->flags |= 0x1000;
        break;
    case 441:
        cls->bus = 2;
        cls->type = 441;
        break;
    case 6664:
        cls->bus = 2;
        cls->type = 451;
        break;
    default:
        if (cls != NULL) {
            free(cls);
            cls = NULL;
        }
        cls = NULL;
        ml_log(0x8000, 1, 2, "%s: Unknown Interest Registration Code!", progname);
        break;
    }
    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: process_data() : dev_attr_mutex lock failed %d <%s>", progname, rc, strerror(rc));
    if (cls != NULL && c != NULL) {
        TAILQ_FOREACH(p, &c->classes, link) {
            if (p->bus == cls->bus && p->type == cls->type) {
                dup = 1;
                break;
            }
        }
        if (dup == 0) {
            TAILQ_INSERT_TAIL(&c->classes, cls, link);
        } else {
            if (cls != NULL) {
                free(cls);
                cls = NULL;
            }
            cls = NULL;
            ml_log(0x8000, 1, 3, "%s: Duplicate registration attempt!", progname);
        }
    }
    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: process_data() : dev_attr_mutex unlock failed %d <%s>", progname, rc,
               strerror(rc));
}

static int fill_card_desc(struct ml_desc *desc, struct ml_card *card, struct ml_mnt *m)
{
    desc->bus = 2;
    desc->type = 441;
    strcpy(desc->manufacturer, "<unknown>");
    if (card->info.product != NULL)
        strncpy(desc->product, card->info.product, 64);
    else
        strcpy(desc->product, "<unknown>");
    if (card->info.serial != 0)
        ultoa(card->info.serial, desc->serial, 10);
    else
        strcpy(desc->serial, "<unknown>");
    desc->vid = card->info.vendor;
    desc->did = card->info.device;
    desc->protocol = card->info.speed;
    desc->speed = card->info.version;
    desc->devno = card->info.slot;
    desc->busno = 0;
    desc->dclass = 0;
    desc->subclass = 0;
    desc->hub_devno = 0;
    desc->hub_port = 0;
    if (m != NULL && m->dev != NULL)
        strncpy(desc->dev, m->dev, 64);
    if (m != NULL && m->path != NULL)
        strncpy(desc->path, m->path, 64);
    if (m != NULL && m->type != NULL)
        strncpy(desc->part, m->type, 10);
    desc->capacity = card->info.capacity;
    return 0;
}

static int fill_usb_desc(struct ml_desc *desc, struct ml_dev *dev, struct ml_mnt *m)
{
    desc->bus = 1;
    desc->type = dev->type;
    strncpy(desc->manufacturer, dev->manufacturer ? dev->manufacturer : "<unknown>", 50);
    strncpy(desc->product, dev->product ? dev->product : "<unknown>", 50);
    strncpy(desc->serial, dev->serial ? dev->serial : "<unknown>", 50);
    desc->busno = dev->busno;
    desc->devno = dev->devno;
    desc->vid = dev->vid;
    desc->did = dev->did;
    desc->dclass = dev->dclass;
    desc->subclass = dev->subclass;
    desc->protocol = dev->protocol;
    desc->hub_devno = dev->hub_devno;
    desc->hub_port = dev->hub_port;
    desc->speed = dev->port_speed;
    if (m != NULL && m->dev != NULL)
        strncpy(desc->dev, m->dev, 64);
    if (m != NULL && m->path != NULL)
        strncpy(desc->path, m->path, 64);
    if (m != NULL && m->type != NULL)
        strncpy(desc->part, m->type, 10);
    desc->capacity = 0;
    desc->iface = dev->iface;
    return 0;
}

int get_descriptors(struct ml_desc *desc)
{
    struct ml_dev *dev;
    struct ml_card *card;
    struct ml_mnt *m;

    if (desc == NULL || desc->path == NULL)
        return -1;
    TAILQ_FOREACH(dev, &ml_state.devs, link) {
        if (desc->path[0] != '\0') {
            TAILQ_FOREACH(m, &dev->mounts, link) {
                if (strcmp(m->path, desc->path) == 0)
                    return fill_usb_desc(desc, dev, m);
            }
        } else if (desc->busno == dev->busno && desc->devno == dev->devno) {
            return fill_usb_desc(desc, dev, NULL);
        }
    }
    TAILQ_FOREACH(card, &cards, link) {
        if (desc->path != NULL) {
            TAILQ_FOREACH(m, &card->mounts, link) {
                if (strcmp(m->path, desc->path) == 0)
                    return fill_card_desc(desc, card, m);
            }
        }
    }
    return EINVAL;
}

static int mount_driver(const char *special, const char *dir, int flags, const char *type, const void *data, int len)
{
    if (mount(special, dir, flags, type, data, len) == -1) {
        ml_log(0x8000, 1, 2, "%s: Mounting %s failed!", progname, special);
        return -1;
    }
    return 0;
}

static int unmount_driver(const char *path, int flags)
{
    if (umount(path, flags) == -1) {
        ml_log(0x8000, 1, 2, "%s: Unmounting %s failed!", progname, path);
        return -1;
    }
    return 0;
}

int switch_usb_driver(int enable, int hcd)
{
    struct stat64 st;
    int rc;

    switch (hcd) {
    case 1:
        rc = stat64("/dev/io-usb/devu-uhci.so", &st);
        if (enable == 0) {
            if (rc == 0)
                return unmount_driver("/dev/io-usb/devu-uhci.so", _MOUNT_FORCE);
            if (rc == -1)
                return mount_driver("devu-uhci.so", "/dev/io-usb/io-usb", _MFLAG_OCB, "io-usb", NULL, 0);
        }
        break;
    case 2:
        rc = stat64("/dev/io-usb/devu-ohci.so", &st);
        if (enable == 0) {
            if (rc == 0)
                return unmount_driver("/dev/io-usb/devu-ohci.so", _MOUNT_FORCE);
            if (rc == -1)
                return mount_driver("devu-ohci.so", "/dev/io-usb/io-usb", _MFLAG_OCB, "io-usb", NULL, 0);
        }
        break;
    case 3:
        rc = stat64("/dev/io-usb/devu-ehci.so", &st);
        if (enable == 0) {
            if (rc == 0)
                return unmount_driver("/dev/io-usb/devu-ehci.so", _MOUNT_FORCE);
            if (rc == -1)
                return mount_driver("devu-ehci.so", "/dev/io-usb/io-usb", _MFLAG_OCB, "io-usb", NULL, 0);
        }
        break;
    }
    return 0;
}
