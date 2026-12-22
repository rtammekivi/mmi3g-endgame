#include <string.h>
#include "lvm.h"
#include "res_config.h"
#include "res_package.h"

extern res_create_t res_package_on_create __asm__("d_0807092c");

int res_package_if_mount(res_object_t *obj, int arg)
{
    res_package_t *pkg = (res_package_t *)obj;
    int ret;
    int res;
    int i;

    if (pkg->base.info.mounted)
        return 0;
    if (pkg->base.callbacks.changing != NULL) {
        res_cb_change_t change = { 0 };

        change.name = pkg->base.info.name;
        change.obj = obj;
        pkg->base.callbacks.changing(0, 0, &change);
    }

    char signature[0x400];
    struct stat st;

    pkg->signature[0] = '\0';
    ret = res_config_read_package(pkg->path, &pkg->config);
    if (ret == 0) {
        strncpy(pkg->base.info.name, pkg->config.name, sizeof(pkg->base.info.name) - 1);
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 977, "Package definition is broken, ensuring unbinding from filedefs\n");
        for (i = 0; i < RES_PACKAGE_MAX; i++)
            pkg->config.filedefs[i][0] = '\0';
    }
    strncpy(signature, pkg->path, sizeof(signature) - 5);
    strcat(signature, ".sig");
    if (stat(signature, &st) == 0) {
        LVM_TRACE(LVM_LOG_ERROR, 991, "Found signature file %s\n", signature);
        strncpy(pkg->signature, signature, 0x3ff);
    }
    if (pkg->base.callbacks.renamed != NULL) {
        res_cb_change_t change = { 0 };

        change.name = pkg->base.info.name;
        change.obj = obj;
        change.f00 = ret;
        res = pkg->base.callbacks.renamed(0, 0, &change);
        if (!RES_BADOBJ(pkg->base.owner))
            pkg->base.owner->ctl(pkg->base.owner, 12, obj);
        if (ret == 0)
            ret = res;
    }
    pkg->base.info.mounted = 0;
    return ret;
}

int res_package_if_dismount(res_object_t *obj)
{
    res_package_t *pkg = (res_package_t *)obj;

    if (pkg->base.info.mounted) {
        if (pkg->base.callbacks.idle != NULL) {
            res_cb_change_t change = { 0 };

            change.name = pkg->base.info.name;
            change.obj = obj;
            ((res_event_t)pkg->base.callbacks.idle)(0, 0, &change);
        }
        if (pkg->base.callbacks.changed != NULL) {
            res_cb_change_t change = { 0 };

            change.name = pkg->base.info.name;
            change.obj = obj;
            pkg->base.callbacks.changed(0, 0, &change);
        }
        pkg->base.info.mounted = 0;
    }
    return 0;
}

res_object_t *res_package_create(const char *name, const res_child_args_t *args)
{
    pthread_mutexattr_t attr;
    res_cb_create_t create;
    res_package_t *pkg;

    pkg = (res_package_t *)res_objbase_create(res_package_if_mount, res_package_if_dismount, res_package_if_ctl, sizeof(*pkg));
    if (pkg != NULL) {
        res_objbase_set_magic(&pkg->base.obj, RES_MAGIC_PACKAGE);
        create.obj = &pkg->base.obj;
        create.name = NULL;
        pthread_mutexattr_init(&attr);
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(&pkg->mutex, &attr);
        strncpy(pkg->base.info.name, name, sizeof(pkg->base.info.name) - 1);
        strncpy(pkg->path, args->path, sizeof(pkg->path) - 1);
        strncpy(pkg->base.info.path, args->path, sizeof(pkg->base.info.path) - 1);
        pkg->base.obj.type = LVM_TPE_PACKAGE;
        pkg->base.info.state = 3;
        if (args->owner != NULL)
            pkg->base.obj.ctl(&pkg->base.obj, 0xb001, args->owner);
        create.name = pkg->base.info.name;
        if (res_package_on_create != NULL)
            res_package_on_create(0, 0, &create);
    }
    return &pkg->base.obj;
}

int res_package_init(res_create_t create)
{
    res_package_on_create = create;
    return 0;
}
