#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_config.h"
#include "res_env.h"
#include "res_filedb.h"
#include "res_filedef.h"
#include "res_package.h"
#include "tool.h"

extern res_create_t res_filedb_on_create __asm__("d_08070118");

int res_filedb_cleanup(res_filedb_t *db, unsigned int flags)
{
    res_process_t process;
    struct stat st;
    struct stat cst;
    char name[0x200];
    struct dirent *entry;
    res_filedef_config_t *config;
    char *path;
    char *conf;
    DIR *d;
    int found = 0;
    int failed = 0;
    int check;
    int broken;
    int ret;

    if (RES_BADOBJ(db)) {
        LVM_TRACE(LVM_LOG_ERROR, 57, "invalid ptr passed\n");
        return -22;
    }
    LVM_TRACE(LVM_LOG_NOTICE, 61, "Performing cleanup operation in %s\n", db->base.info.path);
    d = opendir(db->base.info.path);
    check = flags & 1;
    if (check)
        LVM_TRACE(LVM_LOG_ERROR, 68, "running in check-only mode\n");
    else
        LVM_TRACE(LVM_LOG_ERROR, 73, "running in repair mode\n");
    res_env_process_init(&process, "CLEANUP", 1);
    res_env_process_start(&process, db->base.info.name);
    res_env_process_next(&process);
    if (d != NULL) {
        do {
            entry = readdir(d);
            if (entry != NULL) {
                path = lvm_join_path(db->base.info.path, entry->d_name);
                if (path != NULL) {
                    if (stat(path, &st) == 0 && (st.st_mode & S_IFDIR) && strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                        conf = lvm_join_path(path, entry->d_name);
                        if (conf != NULL) {
                            broken = 0;
                            strcpy(name, conf);
                            strcat(name, ".conf");
                            free(conf);
                            LVM_TRACE(LVM_LOG_INFO, 122, "Checking file %s\n", name);
                            if (tool_assisted_stat_keyword(name, &cst, 3, "filedb config") != 0) {
                                LVM_TRACE(LVM_LOG_ERROR, 126, "Missing configuration file, freeing space\n");
                                broken = 1;
                            } else {
                                config = malloc(sizeof(*config));
                                if (config != NULL) {
                                    ret = res_config_read_filedef(name, config);
                                    if (ret == -12) {
                                        LVM_TRACE(LVM_LOG_ERROR, 142, "Damaged configuration file, freeing space\n");
                                        broken = 1;
                                    } else if (ret == -18) {
                                        LVM_TRACE(LVM_LOG_ERROR, 148, "Could not read configuration file\n");
                                        if (check && res_env_test_global(0x4000000)) {
                                            failed = -1;
                                            LVM_TRACE(LVM_LOG_ERROR, 156, "Cleanup override - critical error.\n");
                                        }
                                    }
                                    res_config_free_filedef(config);
                                    free(config);
                                }
                            }
                            if (broken) {
                                if (!check) {
                                    LVM_TRACE(LVM_LOG_ERROR, 171, "Former file definition %s has been abandoned, deleting\n", name);
                                    tool_forced_delete_directory(path);
                                } else {
                                    LVM_TRACE(LVM_LOG_ERROR, 176, "Former file definition %s has been abandoned\n", name);
                                    found++;
                                }
                            }
                        }
                    }
                    free(path);
                }
            }
        } while (entry != NULL && failed == 0);
        closedir(d);
    }
    res_env_process_stop(&process, 0);
    if (failed)
        return -32;
    return found == 0 ? 0 : -1;

}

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

int res_filedb_if_mount(res_object_t *obj, int arg)
{
    res_filedb_t *db = (res_filedb_t *)obj;
    int ret = 0;
    int failed = 0;
    int res;
    res_cb_change_t change;
    struct stat st;
    struct dirent *entry;
    const char *name;
    char *path;
    DIR *d;
    unsigned int i;

    db->base.info.flags = arg;
    if (!db->base.info.mounted) {
        if (db->base.callbacks.changing != NULL) {
            memset(&change, 0, sizeof(change));
            change.name = db->base.info.name;
            db->base.callbacks.changing(0, 0, &change);
        }
        res = res_filedb_cleanup(db, 1);
        if (res != 0 && res != -32) {
            name = (const char *)res_filedb_if_ctl(obj, RES_CTL_GET_OWNER, NULL);
            if (res_env_test_global(0x80) || res_env_get_repair_storagedev(name)) {
                LVM_TRACE(LVM_LOG_ERROR, 1031, "file database repair has been requested by the command line\n");
                if (res_filedb_if_ctl(obj, RES_CTL_WRITE_ENABLE, NULL)) {
                    res_filedb_cleanup(db, 0);
                    res_filedb_if_ctl(obj, RES_CTL_WRITE_DISABLE, NULL);
                }
            }
        }
        d = opendir(db->base.info.path);
        if (d == NULL)
            ret = -13;
        if (res == -32 && ret == 0)
            ret = -32;
        if (ret == 0) {
            do {
                entry = readdir(d);
                if (entry != NULL) {
                    path = lvm_join_path(db->base.info.path, entry->d_name);
                    if (path != NULL) {
                        if (tool_assisted_stat_keyword(path, &st, 3, "filedb read dir") == 0) {
                            if (!(st.st_mode & S_IFDIR)) {
                                if (lvm_has_suffix(path, ".pkg")) {
                                    res_child_args_t args;
                                    res_object_t *pkg;

                                    args.owner = obj;
                                    args.path = path;
                                    pkg = res_package_create("anonymous_package", &args);
                                    if (pkg != NULL) {
                                        res = pkg->mount(pkg, 0);
                                        if (res == -7) {
                                            LVM_TRACE(LVM_LOG_ERROR, 1100, "Database error, packet definition object already exists!\n");
                                            pkg->ctl(pkg, RES_CTL_FREE, NULL);
                                        } else {
                                            name = (const char *)res_filedb_if_ctl(obj, RES_CTL_GET_OWNER, NULL);
                                            if (res != 0)
                                                LVM_TRACE(LVM_LOG_ERROR, 1111, "Package mounting failed with error code %d\n", res);
                                            if (res == -18 && res_env_test_global(0x4000000)) {
                                                failed = -1;
                                                LVM_TRACE(LVM_LOG_ERROR, 1119, "Mount override - skipping due to read error.\n");
                                                pkg->ctl(pkg, RES_CTL_FREE, NULL);
                                                ret = -32;
                                            }
                                            if (res == -12 && (res_env_test_global(0x80) || res_env_get_repair_storagedev(name))) {
                                                LVM_TRACE(LVM_LOG_ERROR, 1130, "Package definition in %s is broken and will be purged\n", path);
                                                if (pkg->ctl(pkg, RES_CTL_LOCK, (void *)__FUNCTION__) == 0) {
                                                    pkg->ctl(pkg, RES_CTL_DESTROY, NULL);
                                                    pkg->ctl(pkg, RES_CTL_FREE, NULL);
                                                }
                                            } else if (ret == 0) {
                                                for (i = 0; i < RES_FILEDB_MAX; i++) {
                                                    if (db->objects[i] == NULL) {
                                                        db->objects[i] = pkg;
                                                        break;
                                                    }
                                                }
                                            } else {
                                                LVM_TRACE(LVM_LOG_ERROR, 1146, "Ignoring package because of error (%d)\n", ret);
                                            }
                                        }
                                    }
                                }
                            } else if (entry->d_name[0] != '.') {
                                LVM_TRACE(LVM_LOG_DEBUG, 1164, "peeping into [%s]...\n", path);
                                ret = res_filedb_search_and_load_filedef(db, path);
                                if (ret == -32) {
                                    LVM_TRACE(LVM_LOG_ERROR, 1169, "Error loading filedefs, critical\n");
                                    failed = -1;
                                }
                            }
                        }
                        free(path);
                    }
                }
            } while (!res_env_aborted() && entry != NULL && failed == 0);
            closedir(d);
            ret = 0;
        }
        if (db->base.callbacks.renamed != NULL) {
            memset(&change, 0, sizeof(change));
            change.name = db->base.info.name;
            change.f00 = ret;
            change.obj = obj;
            res = db->base.callbacks.renamed(0, 0, &change);
            if (ret == 0)
                ret = res;
        }
        db->base.info.mounted = -1;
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
