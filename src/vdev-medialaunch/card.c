#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mount.h>
#include "vdev-medialaunch.h"

static void unmount_card(struct ml_card *card);
static struct ml_card *find_card(struct ml_card_info *info);
static void free_card(struct ml_card *card);
static int add_card_removal_event(struct ml_interest *n, struct ml_card *card);
static int card_mgr_partition_mount(struct ml_card *card);
static int mount_card_partition(struct ml_card *card, char *dev, char *part, char *type, char *opts);
static int add_current_card_mount(struct ml_card *card, int flags, const char *type, const char *dev,
                                  const char *path, int mode);
static int card_has_partitions(char *dev);

int card_device_insertion(struct ml_card *card)
{
    int rc = 0;
    struct ml_cfg *cfg = NULL;

    if (clock_gettime(CLOCK_REALTIME, &card->inserted) == -1)
        ml_log(0x8000, 1, 4, "%s: clock_gettime() : %s", progname, strerror(errno));
    if ((cfg = find_config(card->info.vendor, card->info.device, "SDCard")) != NULL) {
        card->cfg = cfg;
        TAILQ_INIT(&card->mounts);
        card->unit = strtoul(&card->info.name[strlen(card->info.name) - 1], NULL, 10);
        card->info.type = 441;
        card->cfg = cfg;
        if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
            ml_log(0x8000, 1, 1, "%s: card_device_insertion() : dev_attr_mutex lock failed %d <%s>", progname, rc,
                   strerror(rc));
        TAILQ_INSERT_TAIL(&cards, card, link);
        if ((rc = card_mgr_partition_mount(card)) != 0)
            ml_log(0x8000, 1, 1, "%s: card_mgr_partition_mount() <%s>", progname, strerror(rc));
        if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
            ml_log(0x8000, 1, 1, "%s: card_device_insertion() : dev_attr_mutex unlock failed %d <%s>", progname, rc,
                   strerror(rc));
        ml_trigger_notify(1, 7, 0);
    } else {
        rc = EINVAL;
    }
    return rc;
}

int card_device_removal(struct ml_card_info *info)
{
    struct ml_card *card;
    struct ml_client *c;
    struct ml_interest *n;
    int rc;

    if (info == NULL)
        return EINVAL;
    ml_log(0x8000, 5, 4, "%s: Removed SDC device: Vendor 0x%x - Device 0x%x ", progname,
           info->vendor ? info->vendor : 0, info->device ? info->device : 0);
    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: card_device_removal() : dev_attr_mutex lock failed %d <%s>", progname, rc,
               strerror(rc));
    if ((card = find_card(info)) != NULL) {
        unmount_card(card);
        TAILQ_FOREACH(c, &clients, link) {
            TAILQ_FOREACH(n, &c->interests, link) {
                if (n->dev == card) {
                    if ((rc = add_card_removal_event(n, card)) != 0)
                        ml_log(0x8000, 1, 2, "%s: add_removal_event failed! : <%s>", progname, strerror(rc));
                }
            }
        }
        TAILQ_REMOVE(&cards, card, link);
        free_card(card);
    } else {
        ml_log(0x8000, 1, 2, "%s: Unable to find the removed device in the current device list\n", progname);
    }
    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: card_device_removal() : dev_attr_mutex unlock failed %d <%s>", progname, rc,
               strerror(rc));
    ml_trigger_notify(1, 7, 0);
    return 0;
}

static void unmount_card(struct ml_card *card)
{
    struct ml_mnt *m;

    TAILQ_FOREACH(m, &card->mounts, link) {
        if (!(card->flags & 0x10) && m->mode != 0 && m->dev != NULL)
            unmount_path(m->dev);
    }
}

static struct ml_card *find_card(struct ml_card_info *info)
{
    struct ml_card *card;
    int unit;

    if (info == NULL)
        return NULL;
    unit = strtoul(&info->name[strlen(info->name) - 1], NULL, 10);
    TAILQ_FOREACH(card, &cards, link) {
        if (info->vendor == card->info.vendor && info->device == card->info.device && card->unit == unit)
            break;
    }
    return card;
}

static void free_card(struct ml_card *card)
{
    struct ml_mnt *m;

    if (card == NULL)
        return;
    while ((m = TAILQ_FIRST(&card->mounts)) != NULL) {
        TAILQ_REMOVE(&card->mounts, m, link);
        if (m != NULL) {
            free(m);
            m = NULL;
        }
    }
    free(card);
}

static int add_card_removal_event(struct ml_interest *n, struct ml_card *card)
{
    struct ml_event *ev;
    struct ml_mnt *m;
    struct ml_mnt *copy;

    if (card == NULL || n == NULL)
        return -1;
    if ((ev = calloc(1, sizeof(*ev))) == NULL)
        return ENOMEM;
    ev->bus = 2;
    TAILQ_INIT(&ev->mounts);
    TAILQ_FOREACH(m, &card->mounts, link) {
        if ((copy = calloc(1, sizeof(*copy))) == NULL)
            return ENOMEM;
        copy->flags = m->flags;
        copy->mode = m->mode;
        strncpy(copy->type, m->type, 4);
        strncpy(copy->dev, m->dev, 50);
        strncpy(copy->path, m->path, 50);
        TAILQ_INSERT_TAIL(&ev->mounts, copy, link);
    }
    ev->flags = card->flags;
    ev->dev = card;
    ev->type = card->info.type;
    memcpy(&ev->time, &card->inserted, sizeof(ev->time));
    n->event = ev;
    return 0;
}

static int card_mgr_partition_mount(struct ml_card *card)
{
    struct stat64 st;
    char path[50];
    char buf[50];
    int rc;
    int retries = 70;
    struct {
        char *dos;
        char *qnx;
    } opts;
    int mounted = 0;
    unsigned left;
    int i;
    struct ml_cfg *cfg = NULL;
    int unit;
    int slot;

    memset(buf, 0, 50);
    cfg = card->cfg;
    if (card->info.name != NULL) {
        sprintf(path, "/dev/%s0", card->info.name);
    } else {
        ml_log(0x8000, 1, 2, "%s - Invalid SDCard name!\n", progname);
        return EINVAL;
    }
    while (stat64(path, &st) == -1 && --retries != 0) {
        left = 100;
        while (left = delay(left), left != 0)
            ;
    }
    if (retries == 0) {
        ml_log(0x8000, 1, 2, "%s - Unable to stat %s device entry: %s", progname, path, strerror(errno));
        return ENOENT;
    }
    opts.dos = drvopts != NULL && drvopts->dos.set == 1 ? drvopts->dos.args
               : cfg->dos != NULL ? spaces_to_commas(cfg->dos) : "sfn=lower";
    opts.qnx = drvopts != NULL && drvopts->qnx.set == 1 ? drvopts->qnx.args
               : cfg->qnx4 != NULL ? spaces_to_commas(cfg->qnx4) : NULL;
    mount(path, "/", _MOUNT_ENUMERATE, "", NULL, 0);
    if (card_has_partitions(path) == 0) {
        if (mount_card_partition(card, path, "", "dos", opts.dos) == 0)
            mounted++;
    } else {
        for (i = 0; dos_parts[i] != NULL; i++) {
            if (mount_card_partition(card, path, dos_parts[i], "dos", opts.dos) == 0)
                mounted++;
        }
        for (i = 0; qnx_parts[i] != NULL; i++) {
            if (mount_card_partition(card, path, qnx_parts[i], "qnx4", opts.qnx) == 0)
                mounted++;
        }
        for (i = 0; dos_hidden_parts[i] != NULL; i++) {
            if (mount_card_partition(card, path, dos_hidden_parts[i], "dos", opts.dos) == 0)
                mounted++;
        }
    }
    card->mounted = mounted;
    if (mounted == 0) {
        unit = strtoul(&card->info.name[strlen(card->info.name) - 1], NULL, 10);
        slot = unit == 1 || unit == 2 ? unit : 0;
        sprintf(buf, "ADD_SDC_MSD_IGN_%d_SLOT_%d", 5, slot);
        if ((rc = add_current_card_mount(card, 0, "", "", buf, 0)) != 0)
            ml_log(0x8000, 1, 2, "%s: add_current_card_mount(): <%s>", progname, strerror(rc));
        return 0;
    }
    return 0;
}

static int mount_card_partition(struct ml_card *card, char *dev, char *part, char *type, char *opts)
{
    char src[50];
    char path[50];
    char buf[50];
    int rc;
    int unit;
    int slot;

    memset(path, 0, 50);
    memset(src, 0, 50);
    sprintf(src, "%s%s", dev, part);
    sprintf(path, "/mnt/%s0%s", card->info.name, part);
    if (access(src, F_OK) == 0) {
        if (mount(src, path, ml_attr.ctrl.mount_flags & 0x10 ? 0 : _MOUNT_READONLY, type, opts, opts ? -1 : 0) == -1)
            return -1;
        if (access(path, R_OK | W_OK) == 0) {
            if ((rc = add_current_card_mount(card, 0, part, src, path, 1)) != 0)
                ml_log(0x8000, 1, 2, "%s: Failed to add mount: <%s>", progname, strerror(rc));
            ml_log(0x8000, 1, 4, "MOUNTED READ-WRITE: %s\n", path);
        } else if (access(path, R_OK) == 0) {
            if ((rc = add_current_card_mount(card, 0, part, src, path, 2)) != 0)
                ml_log(0x8000, 1, 2, "%s: Failed to add mount: <%s>", progname, strerror(rc));
            ml_log(0x8000, 1, 4, "%s: MOUNTED READONLY: %s\n", progname, path);
        } else {
            unit = strtoul(&card->info.name[strlen(card->info.name) - 1], NULL, 10);
            slot = unit == 1 || unit == 2 ? unit : 0;
            sprintf(buf, "ADD_SDC_MSD_IGN_%d_SLOT_%d", 4, slot);
            if ((rc = add_current_card_mount(card, 0, "", "", buf, 0)) != 0)
                ml_log(0x8000, 1, 2, "%s: Failed to add mount: <%s>", progname, strerror(rc));
            ml_log(0x8000, 1, 4, "%s: Possible corrupt filesystem : %s\n", progname, path);
        }
    } else {
        return -1;
    }
    return 0;
}

static int add_current_card_mount(struct ml_card *card, int flags, const char *type, const char *dev,
                                  const char *path, int mode)
{
    struct ml_mnt *m;

    if (card == NULL)
        return EINVAL;
    if ((m = calloc(1, sizeof(*m))) == NULL)
        return ENOMEM;
    m->flags = flags;
    if (type != NULL)
        strcpy(m->type, type);
    if (dev != NULL)
        strcpy(m->dev, dev);
    if (path != NULL)
        strcpy(m->path, path);
    m->mode = mode;
    TAILQ_INSERT_TAIL(&card->mounts, m, link);
    return 0;
}

static int card_has_partitions(char *dev)
{
    char path[50];
    int i;

    for (i = 0; i <= 99; i++) {
        sprintf(path, "%st%d", dev, i);
        if (access(path, R_OK) == 0)
            return 1;
    }
    return 0;
}
