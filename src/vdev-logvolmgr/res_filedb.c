#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_env.h"
#include "res_filedb.h"
#include "res_filedef.h"
#include "tool.h"

extern res_create_t res_filedb_on_create __asm__("d_08070118");

res_object_t *res_filedb_find(res_filedb_t *db, const char *name)
{
    res_object_t *ret = NULL;
    res_object_t *obj;
    const char *s;
    unsigned int i;

    for (i = 0; i < RES_FILEDB_MAX; i++) {
        obj = db->objects[i];
        if (res_ptr_valid(obj)) {
            s = (const char *)obj->ctl(obj, RES_CTL_GET_NAME, NULL);
            if (res_ptr_valid(s) && strcmp(s, name) == 0) {
                ret = obj;
                break;
            }
        }
    }
    return ret;
}

int res_filedb_add(res_filedb_t *db, res_object_t *obj)
{
    int ret = -15;
    unsigned int i;

    for (i = 0; i < RES_FILEDB_MAX; i++) {
        if (db->objects[i] == NULL) {
            db->objects[i] = obj;
            ret = 0;
            break;
        }
    }
    return ret;
}

int res_filedb_remove(res_filedb_t *db, res_object_t *obj)
{
    unsigned int i;

    for (i = 0; i < RES_FILEDB_MAX; i++) {
        if (db->objects[i] == obj) {
            db->objects[i] = NULL;
            break;
        }
    }
    return 0;
}

int res_filedb_load_filedef(res_filedb_t *db, const char *path)
{
    res_child_args_t args;
    res_object_t *def;
    int ret = 0;

    args.path = path;
    args.owner = (res_object_t *)db;
    def = res_filedef_create("anonymous_filedef", &args);
    if (res_ptr_valid(def)) {
        def->ctl(def, 0x8001, (void *)db->retries);
        ret = def->mount(def, 0);
        if (ret == -7)
            ret = 0;
        if (ret == -16)
            ret = 0;
        if (ret == 0)
            ret = res_filedb_add(db, def);
        else
            def->ctl(def, RES_CTL_FREE, NULL);
    }
    return ret;
}

int res_filedb_search_and_load_filedef(res_filedb_t *db, const char *dir)
{
    struct dirent *entry;
    int ret = 0;
    int failed = 0;
    char *path;
    DIR *d;

    d = opendir(dir);
    if (d != NULL) {
        do {
            entry = readdir(d);
            if (entry != NULL && lvm_has_suffix(entry->d_name, ".conf")) {
                path = lvm_join_path(dir, entry->d_name);
                if (path != NULL) {
                    ret = res_filedb_load_filedef(db, path);
                    if (ret != 0 && res_env_test_global(0x4000000)) {
                        failed = -1;
                        LVM_TRACE(LVM_LOG_ERROR, 974, "Mount override - filedef unreadable (result = %d).\n", ret);
                        ret = -32;
                    }
                    free(path);
                }
            }
        } while (entry != NULL && failed == 0);
        closedir(d);
    } else {
        ret = -14;
    }
    return ret;
}

int res_filedb_if_dismount(res_object_t *obj)
{
    res_filedb_t *db = (res_filedb_t *)obj;
    unsigned int i;

    if (db->base.info.mounted) {
        if (db->base.callbacks.idle != NULL) {
            res_cb_change_t change = { 0 };

            change.name = db->base.info.name;
            change.obj = obj;
            ((res_event_t)db->base.callbacks.idle)(0, 0, &change);
        }
        for (i = 0; i < RES_FILEDB_MAX; i++) {
            if (db->objects[i] != NULL) {
                db->objects[i]->unmount(db->objects[i]);
                db->objects[i]->ctl(db->objects[i], RES_CTL_FREE, NULL);
                db->objects[i] = NULL;
            }
        }
        if (db->base.callbacks.changed != NULL) {
            res_cb_change_t change = { 0 };

            change.name = db->base.info.name;
            change.obj = obj;
            db->base.callbacks.changed(0, 0, &change);
        }
        db->base.info.mounted = 0;
    }
    return 0;
}

res_object_t *res_filedb_create(const char *name, const res_child_args_t *args)
{
    pthread_mutexattr_t attr;
    res_filedb_t *db;

    db = (res_filedb_t *)res_objbase_create(res_filedb_if_mount, res_filedb_if_dismount, res_filedb_if_ctl, sizeof(*db));
    if (db != NULL) {

        res_objbase_set_magic(&db->base.obj, RES_MAGIC_FILEDB);
        res_cb_create_t create = { 0 };

        create.obj = &db->base.obj;
        pthread_mutexattr_init(&attr);
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(&db->mutex, &attr);
        LVM_TRACE(LVM_LOG_ERROR, 1305, "Creating Filedb at [%s]\n", args->path);
        strncpy(db->base.info.name, name, sizeof(db->base.info.name) - 1);
        strncpy(db->base.info.path, args->path, sizeof(db->base.info.path) - 1);
        db->base.obj.type = LVM_TPE_FILEDB;
        db->base.info.type = LVM_TPE_FILEDB;
        if (args->owner != NULL)
            db->base.obj.ctl(&db->base.obj, 0xb001, args->owner);
        create.name = db->base.info.name;
        if (res_filedb_on_create != NULL)
            res_filedb_on_create(0, 0, &create);
    }
    return &db->base.obj;
}

int res_filedb_init(res_create_t create)
{
    res_filedb_on_create = create;
    return 0;
}
