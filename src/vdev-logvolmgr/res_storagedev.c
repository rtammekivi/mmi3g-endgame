#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "res_storagedev.h"
#include "tool.h"

extern res_create_t res_storagedev_on_create __asm__("d_08070930");

int res_storagedev_init_config_nfm(res_storagedev_t *dev, const char *path)
{
    int ret = 0;
    FILE *fp;

    if (RES_BADOBJ(path))
        return -22;
    LVM_TRACE(LVM_LOG_ERROR, 94, "%s doesn't seem to be accessible, attempting to create\n", path);
    unlink(path);
    fp = fopen(path, "w+");
    if (fp != NULL) {
        fprintf(fp, "This system is not compatible to the inserted medium\n");
        fprintf(fp, "This system is not compatible to the inserted medium\n");
        fprintf(fp, "# This file has been created by the LVM\n");
        fprintf(fp, "confnfmversion=1.0.0\n");
        fprintf(fp, "configfmtversion=1.0.0\n");
        fprintf(fp, "pkgpath=./pkgdb\n");
        fprintf(fp, "version=NONE\n");
        fprintf(fp, "userflags=\n");
        LVM_TRACE(LVM_LOG_ERROR, 111, "%s has been created with default values\n", path);
        fclose(fp);
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 117, "%s could not be created\n", path);
        ret = -1;
    }
    return ret;
}

int res_storagedev_if_dismount(res_object_t *obj)
{
    res_storagedev_t *dev = (res_storagedev_t *)obj;

    if (RES_BADOBJ(obj)) {
        LVM_TRACE(LVM_LOG_ERROR, 135, "invalid ptr passed\n");
        return -22;
    }
    if (dev->base.info.mounted) {
        if (dev->base.callbacks.idle != NULL) {
            res_cb_change_t change = { 0 };

            change.name = dev->base.info.name;
            change.obj = obj;
            ((res_event_t)dev->base.callbacks.idle)(0, 0, &change);
        }
        if (dev->base.owner != NULL) {
            dev->base.owner->ctl(dev->base.owner, RES_CTL_FREE, NULL);
            dev->base.owner = NULL;
            if (dev->base.info.flags & RES_FLAG_SYMLINK)
                tool_fsys_destroy_symlink(dev->base.info.path);
            else
                tool_fsys_dismount(dev->base.info.device, dev->base.info.path, dev->base.info.flags, 0);
        }
        if (dev->base.callbacks.changed != NULL) {
            res_cb_change_t change = { 0 };

            change.name = dev->base.info.name;
            change.obj = obj;
            dev->base.callbacks.changed(0, 0, &change);
        }
        dev->base.info.mounted = 0;
    }
    return 0;
}

void res_storagedev_free(void *p)
{
    free(p);
}

res_object_t *res_storagedev_create(const char *name, const res_storagedev_args_t *args)
{
    pthread_mutexattr_t attr;
    res_storagedev_t *dev;

    dev = (res_storagedev_t *)res_objbase_create(res_storagedev_if_mount, res_storagedev_if_dismount, res_storagedev_if_ctl, sizeof(*dev));
    if (dev != NULL && args != NULL) {
        pthread_mutexattr_init(&attr);
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(&dev->mutex, &attr);
        LVM_TRACE(LVM_LOG_INFO, 1014, "Mountpoint at [%s]\n", args->path);
        strcpy(dev->base.info.name, name);
        strcpy(dev->base.info.path, args->path);
        strcpy(dev->base.info.device, args->device);
        dev->base.info.type = LVM_TPE_STORAGE;

        res_cb_create_t create = { &dev->base.obj, name };

        memcpy(&dev->args, args, sizeof(dev->args));
        dev->base.info.flags = args->flags;
        dev->base.obj.type = LVM_TPE_STORAGE;
        dev->base.obj.magic = RES_MAGIC_STORAGEDEV;
        printf("create: %p\n", res_storagedev_on_create);
        if (res_storagedev_on_create != NULL)
            res_storagedev_on_create(0, 0, &create);
    }
    return &dev->base.obj;
}

int res_storagedev_init(res_create_t create)
{
    printf("base init: %p\n", create);
    res_storagedev_on_create = create;
    return 0;
}
