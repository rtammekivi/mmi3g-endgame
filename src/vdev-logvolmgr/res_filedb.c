#include <dirent.h>
#include <errno.h>
#include <libgen.h>
#include <pthread.h>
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
#include "tool_shmem.h"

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

static int lvm_fdb_unload_filedef_by_name(res_filedb_t *db, const char *name)
{
    res_object_t *obj = res_filedb_find(db, name);

    if (obj != NULL) {
        LVM_TRACE(LVM_LOG_TRACE, 281, "Freeing @ %p\n", obj);
        obj->ctl(obj, RES_CTL_FREE, NULL);
    }
    return 0;
}

static int res_filedb_unload(res_filedb_t *db, const char *name)
{
    res_object_t *obj = res_filedb_find(db, name);

    if (obj != NULL)
        obj->ctl(obj, RES_CTL_FREE, NULL);
    return 0;
}

static int res_filedb_integrate_foreign_package(res_filedb_t *db, res_object_t *obj)
{
    const char *source;
    const char *name;
    char *copy;
    char *target;
    res_child_args_t args;
    res_object_t *pkg;
    int ret = -1;

    if (db == NULL)
        return -1;
    source = (const char *)obj->ctl(obj, 7, NULL);
    copy = strdup(source);
    target = NULL;
    if (copy != NULL) {
        target = lvm_join_path(db->base.info.path, basename(copy));
        free(copy);
    }
    if (target == NULL)
        return -8;
    LVM_TRACE(LVM_LOG_ERROR, 317, "target name found: %s, source was: %s\n", target, source);
    mkdir(db->base.info.path, 0700);
    ret = tool_copy_file(source, target, 0, 0, 4);
    if (ret == 0) {
        char *base = NULL;
        char *signature_target = NULL;
        char *signature = (char *)obj->ctl(obj, RES_CTL_GET_SIGNATURE, NULL);

        if (res_ptr_valid(signature)) {
            if (signature[0] == '\0') {
                LVM_TRACE(LVM_LOG_ERROR, 340, "No signature file found\n");
                signature = NULL;
            } else if (access(signature, R_OK) != 0) {
                LVM_TRACE(LVM_LOG_ERROR, 345, "Signature file does not exist!\n");
                signature = NULL;
            }
        }
        if (res_ptr_valid(signature))
            base = strdup(signature);
        if (res_ptr_valid(base)) {
            signature_target = lvm_join_path(db->base.info.path, basename(base));
            free(base);
        }
        if (res_ptr_valid(signature_target)) {
            LVM_TRACE(LVM_LOG_ERROR, 363, "Signature file: %s, target: %s\n", signature, signature_target);
            ret = tool_copy_file(signature, signature_target, 0, 0, 4);
            free(signature_target);
        }
    }
    if (ret == 0) {
        args.path = target;
        args.owner = &db->base.obj;
        pkg = res_package_create("anonymous_package", &args);
        if (pkg != NULL) {
            ret = pkg->mount(pkg, db->base.info.flags);
            if (ret == -7) {
                name = (const char *)pkg->ctl(pkg, RES_CTL_GET_NAME, NULL);
                if (res_ptr_valid(name)) {
                    LVM_TRACE(LVM_LOG_ERROR, 398, "Package named %s already exists. Unloading image of old package\n", name);
                    res_filedb_unload(db, name);
                }
                LVM_TRACE(LVM_LOG_ERROR, 408, "Trying to mount new package again..\n");
                ret = pkg->mount(pkg, db->base.info.flags);
            }
            if (ret == 0)
                res_filedb_add(db, pkg);
            else
                pkg->ctl(pkg, RES_CTL_FREE, NULL);
        }
    }
    if (target != NULL)
        free(target);
    return ret;
}

static int res_filedb_integrate_foreign_filedef(res_filedb_t *db, res_object_t *def)
{
    int ret = 0;
    char area[0x402] = { 0 };
    char source[0x402] = { 0 };
    char killname[0x402] = { 0 };
    struct stat st;
    const char *name;
    const char *path;
    const char *conf;
    res_object_t *old;
    int state;

    name = (const char *)def->ctl(def, RES_CTL_GET_NAME, NULL);
    path = (const char *)def->ctl(def, 7, NULL);
    conf = (const char *)def->ctl(def, 0x1010, NULL);
    old = res_filedb_find(db, name);
    if (old != NULL) {
        if (old == def) {
            LVM_TRACE(LVM_LOG_ERROR, 454, "Tried to install CURRENT file definition again.\n");
            return 0;
        }
        state = old->ctl(old, RES_CTL_GET_STATE, NULL);
        if (state == 2) {
            LVM_TRACE(LVM_LOG_ERROR, 462, "WARNING: File definition %s already exists and seems to be okay, integration already done.\n", name);
            return 0;
        }
        if (state == 6) {
            LVM_TRACE(LVM_LOG_ERROR, 468, "WARNING: File definition %s is hibernating, won't install\n", name);
            return -4;
        }
    }
    if (def->ctl(def, 0x8053, area) == 0) {
        path = area;
        LVM_TRACE(LVM_LOG_ERROR, 478, "Using special area @ %s\n", path);
        def->ctl(def, 0x8055, source);
        def->ctl(def, 0x8057, killname);
    }
    if (res_filedb_if_ctl(&db->base.obj, RES_CTL_WRITE_ENABLE, NULL) != 0) {
        char *from;
        char *to = NULL;
        char *dir;
        char *killfile;

        from = lvm_join_path(path, "/*");
        dir = lvm_join_path(db->base.info.path, name);

        if (killname[0] != '\0' && res_ptr_valid(dir)) {
            LVM_TRACE(LVM_LOG_ERROR, 505, "killfile check in %s\n", dir);
            killfile = lvm_join_path(dir, killname);
            if (killfile != NULL) {
                LVM_TRACE(LVM_LOG_ERROR, 510, "killfile is %s\n", killfile);
                if (tool_assisted_stat_keyword(killfile, &st, 0, "killfile") == 0) {
                    LVM_TRACE(LVM_LOG_ERROR, 514, "killfile found, removing %s, removing checkpoint cache.\n", dir);
                    tool_forced_delete_directory(dir);
                    tool_delete_checkpoints();
                } else {
                    LVM_TRACE(LVM_LOG_ERROR, 520, "killfile not found\n");
                }
                free(killfile);
            }
        }
        if (res_ptr_valid(from) && res_ptr_valid(dir) && res_ptr_valid(conf)) {
            to = lvm_join_path(dir, "");
            if (res_ptr_valid(to)) {
                LVM_TRACE(LVM_LOG_NOTICE, 537, "from %s to %s\n", from, to);
                if (stat(dir, &st) != 0) {
                    LVM_TRACE(LVM_LOG_NOTICE, 541, "creating directory %s\n", dir);
                    mkdir(dir, 0700);
                }
                LVM_TRACE(LVM_LOG_DEBUG, 549, "starting copy process...\n");
                ret = tool_copy_file(conf, to, 0, 0, ret);
                if (source[0] == '\0') {
                    if (ret == 0)
                        ret = tool_copy_file_silent(from, to, 0, 0, 0);
                } else {
                    LVM_TRACE(LVM_LOG_ERROR, 571, "Will copy specific file (%s)\n", source);
                    if (ret == 0)
                        ret = tool_copy_file(source, to, 0, 0, 8);
                }
                if (old != NULL) {
                    LVM_TRACE(LVM_LOG_ERROR, 585, "Unloading obsolete file definition representation\n");
                    lvm_fdb_unload_filedef_by_name(db, name);
                }
                LVM_TRACE(LVM_LOG_NOTICE, 593, "Loading new/repaired file definition..\n");
                res_filedb_search_and_load_filedef(db, dir);
            }
        }
        if (res_ptr_valid(dir))
            free(dir);
        if (res_ptr_valid(to))
            free(to);
        if (res_ptr_valid(from))
            free(from);
        res_filedb_if_ctl(&db->base.obj, RES_CTL_WRITE_DISABLE, NULL);
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 606, "Could not shift to writeable mode\n");
        ret = -20;
    }
    if (area[0] != '\0')
        def->ctl(def, 0x8054, NULL);
    return ret;
}

int res_filedb_if_ctl(res_object_t *obj, int cmd, void *arg)
{
    res_filedb_t *db = (res_filedb_t *)obj;
    int ret;

    if (res_objbase_check_magic(obj, RES_MAGIC_FILEDB) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 624, "Invalid object type passed.\n");
        return -6;
    }
    switch (cmd) {
    case RES_CTL_GET_NAME:
        if (arg != NULL)
            strcpy(arg, db->base.info.name);
        return (int)db->base.info.name;
    case RES_CTL_SET_CALLBACKS:
        memcpy(&db->base.callbacks, arg, sizeof(db->base.callbacks));
        return 0;
    case RES_CTL_GET_INFO: {
        const char *name = (const char *)res_filedb_if_ctl(obj, RES_CTL_GET_OWNER, NULL);

        if (res_ptr_valid(name))
            strncpy(db->base.info.owner, name, sizeof(db->base.info.owner) - 1);
        memcpy(arg, &db->base.info, sizeof(db->base.info));
        return 0;
    }
    case RES_CTL_GET_PATH:
        return (int)db->base.info.path;
    case RES_CTL_GET_TYPE:
        return LVM_TPE_FILEDB;
    case RES_CTL_GET_OWNER: {
        char *name = NULL;

        if (res_ptr_valid(db->base.owner)) {
            if (db->base.owner->ctl(db->base.owner, RES_CTL_LOCK, (void *)__FUNCTION__) == 0) {
                name = (char *)db->base.owner->ctl(db->base.owner, RES_CTL_GET_OWNER, arg);
                strncpy(db->owner_name, name, 0xfe);
                db->base.owner->ctl(db->base.owner, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                name = db->owner_name;
            }
        } else {
            name = db->base.info.name;
        }
        return (int)name;
    }
    case 0xb001: {
        const char *name;

        db->base.owner = arg;
        name = (const char *)db->base.owner->ctl(arg, RES_CTL_GET_NAME, NULL);
        if (name != NULL)
            snprintf(db->base.info.name, sizeof(db->base.info.name) - 1, "filedb.%s", name);
        else
            strcpy(db->base.info.name, "anonymous filedb");
        return 0;
    }
    case 0x1000:
        if (!res_ptr_valid(arg))
            return -1;
        ret = ((res_object_t *)arg)->ctl(arg, RES_CTL_GET_TYPE, NULL);
        if (ret == LVM_TPE_FILEDEF)
            return res_filedb_integrate_foreign_filedef(db, arg);
        if (ret == LVM_TPE_PACKAGE)
            return res_filedb_integrate_foreign_package(db, arg);
        break;
    case 0x5295:
        if (db->base.owner == NULL)
            return 0;
        return db->base.owner->ctl(db->base.owner, cmd, arg);
    case 0xc:
        if (res_ptr_valid(arg))
            res_filedb_remove(db, arg);
        return 0;
    case 0x8001:
        db->retries = (int)arg;
        break;
    case RES_CTL_WRITE_ENABLE:
    case RES_CTL_WRITE_DISABLE:
        if (db->base.owner == NULL)
            break;
        return db->base.owner->ctl(db->base.owner, cmd, arg);
    case 7:
        return (int)db->base.info.device;
    case RES_CTL_LOCK:
        ret = pthread_mutex_trylock(&db->mutex);
        if (ret != 0) {
            LVM_TRACE(LVM_LOG_INFO, 783, "resource conflict\n");
            ret = pthread_mutex_lock(&db->mutex);
            if (ret != 0)
                LVM_TRACE(LVM_LOG_ERROR, 789, "$E error acquiring mutex. report to developer $E\n");
        }
        if (ret == 0)
            db->locks++;
        return ret;
    case RES_CTL_UNLOCK:
        db->locks--;
        if (db->locks < 0) {
            if (arg != NULL)
                LVM_TRACE(LVM_LOG_ERROR, 809, "$E invalid unlock (%s)\n", (char *)arg);
            else
                LVM_TRACE(LVM_LOG_ERROR, 813, "$E invalid unlock (unknown)\n");
        }
        ret = pthread_mutex_unlock(&db->mutex);
        if (ret != 0)
            LVM_TRACE(LVM_LOG_ERROR, 821, "$E error unlocking mutex. report to developer $E\n");
        return ret;
    case RES_CTL_FREE: {
        res_cb_create_t destroy;

        obj->unmount(obj);
        destroy.name = db->base.info.name;
        destroy.obj = obj;
        db->base.callbacks.destroy(0, 0, &destroy);
        if (res_ptr_valid(db->base.owner))
            db->base.owner->ctl(db->base.owner, 0xc, obj);
        pthread_mutex_destroy(&db->mutex);
        memset(db, 0xd8, sizeof(*db));
        free(db);
        return 0;
    }
    }
    return -1;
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
