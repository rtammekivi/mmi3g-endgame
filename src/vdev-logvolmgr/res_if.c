#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_base.h"
#include "res_callback.h"
#include "res_env.h"
#include "res_error.h"
#include "res_if.h"
#include "res_list.h"
#include "res_storagedev.h"

#define ACIOS_DB_SOURCE "/mnt/lvm/acios_db.ini"
#define ACIOS_DB_TEMP "acios_db.ini.lvm"

int res_checkpoint_flush(void) __asm__("FUN_08062500");
int res_checkpoint_set(const char *name) __asm__("FUN_08061860");
int tool_unlink(const char *path) __asm__("FUN_08061040");
int tool_symlink(const char *target, const char *path) __asm__("FUN_08060f40");
extern int res_list_depth __asm__("d_08070924");
extern int res_recalc_blocked __asm__("d_08070114");

int tool_copy_file(const char *from, const char *to, int f2, int f3, int f4) __asm__("FUN_080603a0");

int res_if_quick_check(const char *name, const char *owner)
{
    res_object_t *obj;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, RES_ANY, RES_ANY, 1, &obj);
    if (ret == 0) {
        ret = obj->ctl(obj, RES_CTL_QUICK_CHECK, NULL);
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_replace_package_on_storage_dev_with_package_by_name(const char *owner, const char *name, const char *target, const char *old,
    int flags)
{
    int ret = 0;
    char filedb[0x100] = { 0 };
    res_process_t process;
    res_info_t info;
    res_object_t *db = NULL;
    res_object_t *package = NULL;
    res_object_t *replaced = NULL;
    res_object_t *device;

    if (owner == NULL || name == NULL || target == NULL || old == NULL)
        return -26;
    res_env_process_init(&process, "REPLACE", 5);
    res_env_process_start(&process, name);
    res_list_lock_keyword(__FUNCTION__);
    if (strcmp(target, owner) == 0)
        ret = -22;
    if (strcmp(old, name) == 0)
        ret = -22;
    if (ret == 0) {
        ret = res_find_resource_by_name(name, owner, LVM_TPE_PACKAGE, RES_ANY, 1, &package);
        if (ret == 0 && res_ptr_valid(package) && res_env_test_global(0x200000)) {
            if (package->ctl(package, RES_CTL_GET_INFO, &info) == 0 && info.authentic == 0)
                ret = -10;
        }
    }
    if (ret != 0)
        package = NULL;
    if (ret == 0) {
        snprintf(filedb, sizeof(filedb) - 1, "filedb.%s", target);
        ret = res_find_resource_by_name(filedb, target, LVM_TPE_FILEDB, RES_ANY, 1, &db);
        if (ret != 0) {
            LVM_TRACE(LVM_LOG_ERROR, 138, "Could not find filedb on target device\n");
            db = NULL;
        }
    }
    if (ret == 0) {
        ret = res_find_resource_by_name(old, target, LVM_TPE_PACKAGE, RES_ANY, 1, &replaced);
        if (ret != 0) {
            LVM_TRACE(LVM_LOG_ERROR, 154, "Couldn't find package to be replaced\n");
            replaced = NULL;
        }
    }
    if (ret == 0 && res_ptr_valid(db)) {
        if (db->ctl(db, RES_CTL_WRITE_ENABLE, NULL) > 0) {
            ret = db->ctl(db, 0x1000, package);
            if (res_env_test_global(0x10000) && ret == 0) {
                LVM_TRACE(LVM_LOG_ERROR, 172, "transfer OK, performing quick coherency check\n");
                ret = res_if_quick_check(target, name);
                if (ret != 0)
                    LVM_TRACE(LVM_LOG_ERROR, 177, "Check failed with error %d\n", ret);
            }
        } else {
            ret = -20;
        }
    }
    if (ret == 0 && res_ptr_valid(db)) {
        res_recalculate_dependencies();
        if (ret == 0 && res_ptr_valid(replaced)) {
            if (res_env_test_global(0x4000)) {
                ret = res_find_resource_by_name(target, target, LVM_TPE_STORAGE, RES_ANY, 1, &device);
                if (ret == 0 && res_ptr_valid(device)) {
                    device->ctl(device, RES_CTL_ZAP, NULL);
                    device->ctl(device, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                }
            }
            ret = replaced->ctl(replaced, RES_CTL_DESTROY, NULL);
            if (ret == 0) {
                replaced->ctl(replaced, RES_CTL_FREE, NULL);
                replaced = NULL;
            }
            res_recalculate_dependencies();
        }
        if (ret == 0 && res_ptr_valid(package)) {
            package->ctl(package, 0x8056, (void *)flags);
            ret = package->ctl(package, RES_CTL_INSTALL, db);
        }
        db->ctl(db, RES_CTL_WRITE_DISABLE, NULL);
    }
    if (package != NULL)
        package->ctl(package, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    if (replaced != NULL)
        replaced->ctl(replaced, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    if (db != NULL)
        db->ctl(db, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    res_recalculate_dependencies();
    res_env_process_stop(&process, ret);
    res_list_unlock();
    return ret;
}

int res_if_install_package_to_storage_dev_by_name(const char *owner, const char *name, const char *target,
    int flags)
{
    char filedb[0x100] = { 0 };
    res_info_t info;
    res_object_t *from;
    res_object_t *package;
    res_object_t *to;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    res_recalc_blocked = 1;
    snprintf(filedb, sizeof(filedb) - 1, "filedb.%s", owner);
    ret = res_find_resource_by_name(filedb, owner, LVM_TPE_FILEDB, RES_ANY, 1, &from);
    if (ret == 0) {
        ret = res_find_resource_by_name(name, owner, LVM_TPE_PACKAGE, RES_ANY, 1, &package);
        if (ret == 0) {
            if (res_env_test_global(0x200000)) {
                if (package->ctl(package, RES_CTL_GET_INFO, &info) == 0 && info.authentic == 0)
                    ret = -10;
            }
            if (ret == 0) {
                snprintf(filedb, sizeof(filedb) - 1, "filedb.%s", target);
                ret = res_find_resource_by_name(filedb, target, LVM_TPE_FILEDB, RES_ANY, 1, &to);
                if (ret == 0) {
                    if (to->ctl(to, RES_CTL_WRITE_ENABLE, NULL) == 0) {
                        ret = -20;
                    } else {
                        package->ctl(package, 0x8056, (void *)flags);
                        ret = package->ctl(package, RES_CTL_INSTALL, to);
                        to->ctl(to, RES_CTL_WRITE_DISABLE, NULL);
                        if (res_env_test_global(0x10000) && ret == 0) {
                            LVM_TRACE(LVM_LOG_ERROR, 347, "transfer OK, performing quick coherency check\n");
                            ret = res_if_quick_check(target, name);
                            if (ret != 0)
                                LVM_TRACE(LVM_LOG_ERROR, 352, "Check failed with error %d\n", ret);
                        }
                    }
                    to->ctl(to, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                }
                package->ctl(package, RES_CTL_UNLOCK, (void *)__FUNCTION__);
            } else {
                package->ctl(package, RES_CTL_UNLOCK, (void *)__FUNCTION__);
            }
        }
        from->ctl(from, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_recalc_blocked = 0;
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_initialize_storagedev(const char *name)
{
    res_object_t *obj = NULL;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, name, LVM_TPE_STORAGE, RES_ANY, 1, &obj);
    if (ret == 0 && res_ptr_valid(obj)) {
        if (obj->ctl(obj, RES_CTL_LOCK, NULL) == 0) {
            ret = obj->ctl(obj, RES_CTL_INITIALIZE, NULL);
            if (ret == 0) {
                ret = obj->unmount(obj);
                if (ret == 0)
                    ret = obj->mount(obj, 0);
            }
            obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
        }
    }
    res_checkpoint_flush();
    res_checkpoint_set("integrity_check");
    res_list_unlock();
    return ret;
}

int res_if_create_storage_device(const char *name, const res_storagedev_args_t *args)
{
    res_object_t *obj = NULL;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    if (res_find_resource_by_name(name, name, LVM_TPE_STORAGE, RES_ANY, 1, &obj) == 0) {
        LVM_TRACE(LVM_LOG_ERROR, 464, "storage device %s already exists\n", name);
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
        ret = RES_E_EXISTS;
    } else {
        ret = 0;
        obj = res_storagedev_create(name, args);
        if (obj != NULL) {
            res_callbacks_t callbacks = { 0 };

            callbacks.create = res_cb_on_object_create;
            callbacks.destroy = res_cb_on_object_destroy;
            callbacks.changing = res_cb_on_object_changing;
            callbacks.renamed = res_cb_on_object_renamed;
            callbacks.changed = res_cb_on_object_changed;
            callbacks.idle = res_cb_on_idle;
            obj->ctl(obj, RES_CTL_SET_CALLBACKS, &callbacks);
        }
    }
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_mount_storage_device(const char *name)
{
    res_object_t *obj = NULL;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    if (res_find_resource_by_name(name, name, LVM_TPE_STORAGE, RES_ANY, 1, &obj) == 0) {
        ret = obj->mount(obj, 0);
        obj->ctl(obj, RES_CTL_UNLOCK, NULL);
    } else {
        ret = RES_E_NOT_FOUND;
    }
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_discard_orphans(const char *owner)
{
    int ret = RES_E_NO_MEMORY;
    int zapped = 0;
    res_result_t *result;

    res_list_lock_keyword(__FUNCTION__);
    result = calloc(sizeof(*result), 1);
    if (result != NULL) {
        result->max = RES_RESULT_MAX;
        ret = res_get_objects_by_specification(NULL, owner, LVM_TPE_FILEDEF, RES_ANY, 1, result);
    }
    if (ret == 0 && result != NULL) {
        int i;

        for (i = 0; i < result->count; i++) {
            res_object_t *obj = result->entries[i].obj;

            if (!res_ptr_valid(obj))
                continue;
            if (obj->ctl(obj, RES_CTL_GET_REFCOUNT, NULL) == 0) {
                int err;

                if (res_env_test_global(0x4000) && !zapped) {
                    res_object_t *dev;

                    ret = res_find_resource_by_name(owner, owner, LVM_TPE_STORAGE, RES_ANY, 1, &dev);
                    if (ret == 0 && res_ptr_valid(dev)) {
                        dev->ctl(dev, RES_CTL_ZAP, NULL);
                        dev->ctl(dev, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                        zapped = 1;
                    }
                }
                err = obj->ctl(obj, RES_CTL_DESTROY, NULL);
                if (ret == 0)
                    ret = err;
                obj->ctl(obj, RES_CTL_FREE, NULL);
            } else {
                obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
            }
        }
    }
    res_checkpoint_flush();
    res_checkpoint_set("integrity_check");
    if (result != NULL)
        free(result);
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_remove_file_definition(const char *owner, const char *name)
{
    res_object_t *obj;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, LVM_TPE_FILEDEF, RES_ANY, 1, &obj);
    if (ret == 0) {
        if (res_env_test_global(0x4000)) {
            res_object_t *dev;

            ret = res_find_resource_by_name(owner, owner, LVM_TPE_STORAGE, RES_ANY, 1, &dev);
            if (ret == 0 && res_ptr_valid(dev)) {
                dev->ctl(dev, RES_CTL_ZAP, NULL);
                dev->ctl(dev, RES_CTL_UNLOCK, (void *)__FUNCTION__);
            }
        }
        obj->ctl(obj, RES_CTL_DESTROY, NULL);
        obj->ctl(obj, RES_CTL_FREE, NULL);
        obj = NULL;
    }
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_remove_package(const char *owner, const char *name)
{
    res_object_t *obj;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, LVM_TPE_PACKAGE, RES_ANY, 1, &obj);
    if (ret == 0) {
        if (res_env_test_global(0x4000)) {
            res_object_t *dev;

            ret = res_find_resource_by_name(owner, owner, LVM_TPE_STORAGE, RES_ANY, 1, &dev);
            LVM_TRACE(LVM_LOG_ERROR, 746, "Zapping storage device %s\n", owner);
            if (ret == 0 && res_ptr_valid(dev)) {
                dev->ctl(dev, RES_CTL_ZAP, NULL);
                dev->ctl(dev, RES_CTL_UNLOCK, (void *)__FUNCTION__);
            } else {
                LVM_TRACE(LVM_LOG_ERROR, 757, "storage device %s not found!\n", owner);
            }
        }
        ret = obj->ctl(obj, RES_CTL_DESTROY, NULL);
        if (ret == 0) {
            obj->ctl(obj, RES_CTL_FREE, NULL);
            obj = NULL;
        } else {
            obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
        }
    }
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_show_resources(const char *owner)
{
    res_info_t info;
    char line[0x201];
    int i = 0;
    int n = 0;
    int ret = 0;

    res_list_lock_keyword(__FUNCTION__);
    res_recalc_blocked = 1;
    res_env_message(400, "Resources maintained by the LVM:");
    for (; i != -1; i = RES_LIST_NEXT(i)) {
        res_object_t *obj = res_list[i].obj;

        if (obj != NULL && obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__) == 0) {
            if (obj->ctl(obj, RES_CTL_GET_TYPE, NULL) != LVM_TPE_FILEDB) {
                ret = obj->ctl(obj, RES_CTL_GET_INFO, &info);
                if (ret == 0 && (owner == NULL || strcmp(owner, info.owner) == 0)) {
                    const char *flags = NULL;

                    memset(line, 0, sizeof(line));
                    if (obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__) == 0) {
                        flags = (const char *)obj->ctl(obj, RES_CTL_GET_ERROR_TEXT, NULL);
                        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                    }
                    if (RES_BADOBJ(flags))
                        flags = NULL;
                    snprintf(line, sizeof(line) - 1, "SEQ%02d,%s,%s,%s,%s,%s,%d,%llu,%llu,%s,%s", n++, info.name,
                        res_objbase_type_name(info.type), info.owner, info.path, info.version, info.state, info.size, info.space,
                        flags ? flags : "##INVALID##", info.kind);
                    res_env_message(300, line);
                }
            }
            obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
        }
    }
    if (ret < 0) {
        res_recalc_blocked = 0;
        res_list_unlock();
        return ret;
    }
    res_recalc_blocked = 0;
    res_list_unlock();
    return ret;
}

int res_if_show_package(const char *owner, const char *name)
{
    res_info_t info;
    char text[0x201];
    res_info_t item;
    res_package_set_t set;
    char checks[0x60];
    char hash[0x24];
    res_object_t *obj;
    res_result_t *list;
    const char *type;
    const char *market;
    const char *value;
    const unsigned char *md5;
    int ret;
    int n;
    unsigned int i;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, LVM_TPE_PACKAGE, RES_ANY, 1, &obj);
    if (ret == 0 && res_ptr_valid(obj)) {
        list = calloc(sizeof(*list), 1);
        if (list != NULL) {
            list->max = 0x80;
            list->count = 0;
            ret = obj->ctl(obj, RES_CTL_GET_FILEDEFS, list);
            if (ret == 0) {
                memset(text, 0, sizeof(text));
                for (n = 0; n < list->count; n++) {
                    if (n < list->max) {
                        if (res_ptr_valid(list->entries[n].obj)) {
                            if (list->entries[n].obj->ctl(list->entries[n].obj, RES_CTL_GET_INFO, &item) == 0) {
                                switch (item.type) {
                                case LVM_TPE_PACKAGE:
                                    type = "PACKAGE";
                                    break;
                                case LVM_TPE_STORAGE:
                                    type = "STORAGE";
                                    break;
                                case LVM_TPE_FILEDEF:
                                    type = "FILEDEF";
                                    break;
                                case LVM_TPE_FILEDB:
                                    type = "FILEDB";
                                    break;
                                default:
                                    type = "UNKNOWN_TYPE";
                                    break;
                                }
                                snprintf(text, 0x200, "SEQ%02d,%s=%s,%s,%s,%s,%s", n, type, item.name, item.path, item.owner, item.version,
                                    item.kind);
                                res_env_message(301, text);
                            }
                        } else {
                            snprintf(text, 0x200, "SEQ%02d,FILEDEF=%s,%s,%s,%s,%s", n, list->entries[n].name, "##INVALID##", "##INVALID##",
                                "##INVALID##", "##INVALID##");
                            res_env_message(301, text);
                        }
                    }
                }
                ret = obj->ctl(obj, RES_CTL_GET_INFO, &info);
                if (ret == 0 && obj->ctl(obj, RES_CTL_LOCK, (void *)__FUNCTION__) == 0) {
                    market = (const char *)obj->ctl(obj, RES_CTL_GET_MARKET, NULL);
                    if (res_ptr_valid(market)) {
                        snprintf(text, 0x200, "SEQ%02d,MARKET=%s", n++, market);
                        res_env_message(301, text);
                    }
                    snprintf(text, 0x200, "SEQ%02d,VERSION=%s", n++, info.version);
                    res_env_message(301, text);
                    value = (const char *)obj->ctl(obj, RES_CTL_GET_CUSTOMER, NULL);
                    if (res_ptr_valid(market)) {
                        snprintf(text, 0x200, "SEQ%02d,CUSTOMER=%s", n++, value);
                        res_env_message(301, text);
                    }
                    snprintf(text, 0x200, "SEQ%02d,TYPE=%s", n++, info.kind);
                    res_env_message(301, text);
                    value = (const char *)obj->ctl(obj, RES_CTL_GET_ERROR_TEXT, NULL);
                    if (res_ptr_valid(value)) {
                        snprintf(text, 0x200, "SEQ%02d,USERFLAGS=%s", n++, value);
                        res_env_message(301, text);
                    }
                    snprintf(text, 0x200, "SEQ%02d,CONDITION=%d", n++, info.state);
                    res_env_message(301, text);
                    value = (const char *)obj->ctl(obj, RES_CTL_GET_DESCRIPTION, NULL);
                    if (res_ptr_valid(value)) {
                        snprintf(text, 0x200, "SEQ%02d,DESCRIPTION=%s", n++, value);
                        res_env_message(301, text);
                    }
                    if (obj->ctl(obj, RES_CTL_GET_SET, &set) == 0) {
                        snprintf(text, 0x200, "SEQ%02d,SET=%s,%d,%d,%s", n++, set.type, set.current_disk, set.overall_disks, set.next_package);
                        res_env_message(301, text);
                    }
                    value = (const char *)obj->ctl(obj, RES_CTL_GET_PROJECT, NULL);
                    if (res_ptr_valid(value)) {
                        snprintf(text, 0x200, "SEQ%02d,PROJECT=%s", n++, value);
                        res_env_message(301, text);
                    }
                    snprintf(text, 0x200, "SEQ%02d,SIZE=%llu", n++, info.size);
                    res_env_message(301, text);
                    snprintf(text, 0x200, "SEQ%02d,NAME=%s", n++, info.name);
                    res_env_message(301, text);
                    memset(checks, 0, sizeof(checks));
                    if (info.checks & 1)
                        strcat(checks, "BROKEN,");
                    if (info.checks & 2)
                        strcat(checks, "ERROR,");
                    if (info.checks & 4)
                        strcat(checks, "KEY0,");
                    if (info.checks == 0)
                        strcat(checks, "NONE,");
                    if (info.checks & 8)
                        strcat(checks, "PARTIAL,");
                    strcat(checks, "CHECKED");
                    snprintf(text, 0x200, "SEQ%02d,PROTECTION=%s", n++, checks);
                    res_env_message(301, text);
                    md5 = (const unsigned char *)obj->ctl(obj, RES_CTL_GET_DIGEST, NULL);
                    if (res_ptr_valid(md5)) {
                        for (i = 0; i < 16; i++)
                            sprintf(hash + i * 2, "%02x", md5[i]);
                        snprintf(text, 0x200, "SEQ%02d,HASH=%s", n++, hash);
                        res_env_message(301, text);
                    }
                    value = (const char *)obj->ctl(obj, RES_CTL_GET_SIGNATURE, NULL);
                    if (res_ptr_valid(value) && *value != '\0') {
                        snprintf(text, 0x200, "SEQ%02d,SIGNATURE=%s", n++, value);
                        res_env_message(301, text);
                    }
                    obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                }
            }
            free(list);
        }
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_list_unlock();
    return ret;
}

int res_install_package_to_filedb(res_object_t *package, res_object_t *filedb)
{
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = filedb->ctl(filedb, RES_CTL_INSTALL, package);
    res_list_unlock();
    return ret;
}

int res_if_destroy_storage_device(const char *name)
{
    res_object_t *obj;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, name, LVM_TPE_STORAGE, RES_ANY, 1, &obj);
    if (ret == 0) {
        ret = obj->unmount(obj);
        obj->ctl(obj, RES_CTL_FREE, NULL);
        obj = NULL;
    }
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_unmount_storage_device(const char *name)
{
    res_object_t *obj;
    int ret;

    ret = res_find_resource_by_name(name, name, LVM_TPE_STORAGE, RES_ANY, 1, &obj);
    if (ret == 0)
        ret = obj->unmount(obj);
    return ret;
}

int res_get_locked_storagedev(const char *name, res_object_t **result)
{
    int ret;

    ret = res_find_resource_by_name(name, name, LVM_TPE_STORAGE, 2, 1, result);
    if (ret != 0)
        LVM_TRACE(LVM_LOG_ERROR, 1310, "Could not find storage device [%s]\n", name);
    return ret;
}

static const char *res_file_extension(const char *name)
{
    const char *ext;

    do {
        ext = name;
        if (ext == NULL) {
            ext = "";
            break;
        }
        name = strchr(ext + 1, '.');
    } while (name != NULL);
    return ext + (*ext == '.');
}

int res_if_solidify_file_positions(const char *ini, const char *path, int remove)
{
    int ret = 0;
    FILE *file = fopen(ini, "r");

    if (file != NULL) {
        while (!feof(file)) {
            char line[0x201];

            if (fgets(line, sizeof(line) - 1, file) == NULL)
                continue;
            lvm_strip_path_newlines(line);
            if (memcmp(line, "#MNT(", 5) == 0) {
                char delim[] = "():";
                char *text = strdup(line + 5);

                if (text != NULL) {
                    char *name = strtok(text, delim);

                    if (name != NULL) {
                        char link[0x100];
                        char *target;

                        memset(link, 0, sizeof(link));
                        snprintf(link, sizeof(link) - 1, "%s/%s.%s", path, name, res_file_extension(line));
                        target = strstr(line, ": ");
                        if (target != NULL && strlen(target) > 2 && (target += 2) != NULL) {
                            if (remove)
                                LVM_TRACE(LVM_LOG_ERROR, 1508, "Deleting permanent symlink at %s, pointing to %s\n", link, target);
                            tool_unlink(link);
                            if (!remove) {
                                int err;

                                LVM_TRACE(LVM_LOG_ERROR, 1519, "Creating permanent symlink at %s, pointing to %s\n", link, target);
                                err = tool_symlink(target, link);
                                if (ret == 0)
                                    ret = err;
                            }
                        }
                    }
                }
                if (text != NULL)
                    free(text);
            }
        }
        fclose(file);
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 1539, "could not open %s\n", ini);
    }
    return ret;
}

int res_if_thorough_check(const char *name, const char *owner)
{
    res_object_t *obj;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, RES_ANY, RES_ANY, 1, &obj);
    if (ret == 0) {
        ret = obj->ctl(obj, RES_CTL_THOROUGH_CHECK, NULL);
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_recalculate_dependencies();
    res_list_unlock();
    return ret;
}

int res_if_update_acios_db(const char *name, int remove)
{
    res_object_t *obj;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_get_locked_storagedev(name, &obj);
    if (ret == 0) {
        const char *path = (const char *)obj->ctl(obj, RES_CTL_GET_PATH, NULL);

        if (!RES_BADOBJ(path)) {
            char *ini = lvm_join_path(path, res_env_get_acios_db());
            char *temp = lvm_join_path(path, ACIOS_DB_TEMP);

            if (ini != NULL && temp != NULL) {
                if (obj->ctl(obj, RES_CTL_WRITE_ENABLE, NULL) > 0) {
                    obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                    LVM_TRACE(LVM_LOG_ERROR, 1719, "transferring acios_db.ini to storage device hd0 (%s), lock count %d\n", ini, res_list_depth);
                    res_list_unlock();
                    unlink(ini);
                    ret = tool_copy_file(ACIOS_DB_SOURCE, temp, 0, 0, 4);
                    if (ret == 0) {
                        LVM_TRACE(LVM_LOG_ERROR, 1729, "renaming %s to %s\n", temp, ini);
                        if (rename(temp, ini) != 0) {
                            ret = RES_E_IO;
                            LVM_TRACE(LVM_LOG_ERROR, 1736, "could not rename: %s to %s, errno %s\n", temp, ini, strerror(errno));
                        } else {
                            ret = res_if_solidify_file_positions(ini, path, remove);
                        }
                    } else {
                        LVM_TRACE(LVM_LOG_ERROR, 1746, "Error transferring acios_db.ini\n");
                    }
                    res_list_lock_keyword(__FUNCTION__);
                    if (res_get_locked_storagedev(name, &obj) == 0)
                        obj->ctl(obj, RES_CTL_WRITE_DISABLE, NULL);
                }
            } else {
                ret = RES_E_NO_MEMORY;
            }
            if (ini != NULL)
                free(ini);
            if (temp != NULL)
                free(temp);
        }
        if (obj != NULL)
            obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_list_unlock();
    return ret;
}

int res_if_activate_package(const char *owner, const char *name, const char *path)
{
    res_object_t *obj = NULL;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, LVM_TPE_PACKAGE, 2, 1, &obj);
    if (ret == 0) {
        LVM_TRACE(LVM_LOG_ERROR, 1803, "Package found, activating\n");
        if (path != NULL)
            ret = obj->ctl(obj, RES_CTL_ACTIVATE, (void *)path);
        else
            ret = obj->ctl(obj, RES_CTL_ACTIVATE, "/database");
        if (ret == 0) {
            if (res_env_test_global(0x40)) {
                LVM_TRACE(LVM_LOG_ERROR, 1814, "Flushing checkpoint cache after activation\n");
                res_checkpoint_flush();
            }
        } else {
            LVM_TRACE(LVM_LOG_ERROR, 1820, "Activation failed with error %d\n", ret);
        }
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_list_unlock();
    if (!res_env_test_global(0x40000)) {
        if (ret == 0) {
            LVM_TRACE(LVM_LOG_ERROR, 1832, "Activation succeeded, proceeding to acios_db.ini updates\n");
            if (res_env_test_global(0x20)) {
                ret = res_if_update_acios_db(owner, 0);
                if (ret == 0)
                    LVM_TRACE(LVM_LOG_ERROR, 1840, "acios_db.ini update OK\n");
                else
                    LVM_TRACE(LVM_LOG_ERROR, 1844, "acios_db.ini update failed\n");
            }
            if (res_env_test_global(0x8000)) {
                ret = res_if_replicate_acios_db(path, 0);
                if (ret == 0)
                    LVM_TRACE(LVM_LOG_ERROR, 1854, "acios_db.ini replication OK\n");
                else
                    LVM_TRACE(LVM_LOG_ERROR, 1858, "acios_db.ini replication failed\n");
            }
        }
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 1887, "Automatic acios_db.ini update disabled.\n");
    }
    if (ret == 0 && res_env_test_global(0x1000000))
        res_if_discard_orphans(owner);
    return ret;
}

int res_if_declare_status(const char *name, int bad)
{
    res_object_t *obj;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, name, LVM_TPE_STORAGE, RES_ANY, 1, &obj);
    if (ret == 0 && res_ptr_valid(obj)) {
        if (bad)
            ret = obj->ctl(obj, RES_CTL_DECLARE_BAD, NULL);
        else
            ret = obj->ctl(obj, RES_CTL_DECLARE_GOOD, NULL);
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_list_unlock();
    return ret;
}

int res_if_set_key(const char *option, const char *key)
{
    int ret = 0;

    res_list_lock();
    if (strcmp(option, "-K") == 0 || strcmp(option, "CCK") == 0)
        res_env_set_key(key);
    else
        ret = RES_E_NOT_IMPLEMENTED;
    res_list_unlock();
    return ret;
}

int res_if_update_symlinks(const char *name)
{
    int ret = 0;

    if (res_env_test_global(0x20))
        ret = res_if_update_acios_db(name, 0);
    return ret;
}

int res_if_deactivate_package(const char *owner, const char *name, const char *path)
{
    res_object_t *obj = NULL;
    int removed = 0;
    int ret;

    res_list_lock_keyword(__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, LVM_TPE_PACKAGE, 2, 1, &obj);
    res_list_unlock();
    if (ret == 0) {
        LVM_TRACE(LVM_LOG_ERROR, 2011, "---------- Removing old symbolic links\n");
        if (res_env_test_global(0x20)) {
            LVM_TRACE(LVM_LOG_ERROR, 2015, "Deleting symlinks upon package deactivation...\n");
            res_if_update_acios_db(owner, -1);
            removed++;
        }
        if (res_env_test_global(0x8000)) {
            removed++;
            res_if_replicate_acios_db(path, -1);
        }
    }
    res_list_lock_keyword(__FUNCTION__);
    if (res_ptr_valid(obj) && ret == 0)
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    ret = res_find_resource_by_name(name, owner, LVM_TPE_PACKAGE, 2, 1, &obj);
    if (ret == 0) {
        if (path != NULL)
            ret = obj->ctl(obj, RES_CTL_DEACTIVATE, (void *)path);
        else
            ret = obj->ctl(obj, RES_CTL_DEACTIVATE, "/database");
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    res_list_unlock();
    LVM_TRACE(LVM_LOG_ERROR, 2061, "---------- Recreating symbolic links\n");
    if (!res_env_test_global(0x40000)) {
        if (ret == 0 || removed != 0) {
            if (res_env_test_global(0x20))
                ret = res_if_update_acios_db(owner, 0);
            if (res_env_test_global(0x8000))
                ret = res_if_replicate_acios_db(path, 0);
        }
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 2085, "Automatic acios_db.ini update disabled.\n");
    }
    return ret;
}

int res_if_set_flags(unsigned int flags, char enable)
{
    res_list_lock();
    if (enable)
        res_env_set_global(flags);
    else
        res_env_clear_global(flags);
    res_list_unlock();
    return 0;
}

int res_delete_package_by_name(const char *name, const char *owner)
{
    res_object_t *obj;
    int ret;

    if (name != NULL && owner != NULL)
        return RES_E_PARAMETER;
    ret = res_find_resource_by_name(name, owner, LVM_TPE_PACKAGE, RES_ANY, 1, &obj);
    if (ret == 0) {
        obj->ctl(obj, RES_CTL_FREE, NULL);
        obj = NULL;
    } else {
        obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
    }
    return ret;
}

int res_delete_file_definition_by_name(const char *name, const char *owner)
{
    res_object_t *obj;
    int ret;

    if (name != NULL && owner != NULL)
        return RES_E_PARAMETER;
    res_list_lock_keyword("delete_filedef");
    ret = res_find_resource_by_name(name, owner, LVM_TPE_FILEDEF, RES_ANY, 1, &obj);
    if (ret == 0) {
        if (obj->ctl(obj, RES_CTL_GET_REFCOUNT, NULL) != 0) {
            LVM_TRACE(LVM_LOG_INFO, 2187, "Won't allow deletion of filedef as object is still referenced\n");
            ret = RES_E_REFERENCED;
        }
        if (ret == 0) {
            if (res_env_test_global(0x4000)) {
                res_object_t *dev;

                LVM_TRACE(LVM_LOG_ERROR, 2198, "Zapping storage device %s\n", owner);
                if (res_find_resource_by_name(owner, owner, LVM_TPE_STORAGE, RES_ANY, 1, &dev) == 0 && res_ptr_valid(dev)) {
                    dev->ctl(dev, RES_CTL_ZAP, NULL);
                    dev->ctl(dev, RES_CTL_UNLOCK, (void *)__FUNCTION__);
                } else {
                    LVM_TRACE(LVM_LOG_ERROR, 2216, "Could not find storage device!\n");
                }
            }
            ret = obj->ctl(obj, RES_CTL_DESTROY, NULL);
            obj->ctl(obj, RES_CTL_FREE, NULL);
            obj = NULL;
        } else {
            obj->ctl(obj, RES_CTL_UNLOCK, (void *)__FUNCTION__);
        }
    }
    res_list_unlock();
    return ret;
}

int res_if_replicate_acios_db(const char *path, int remove)
{
    int ret = -26;
    char *from;
    char *to;
    int copied;

    LVM_TRACE(LVM_LOG_ERROR, 1623, "replicating files to %s, delete %d\n", path, remove);
    if (path != NULL) {
        from = lvm_join_path(path, ACIOS_DB_TEMP);
        to = lvm_join_path(path, res_env_get_acios_db());
        if (to == NULL || from == NULL) {
            ret = -8;
        } else {
            copied = tool_copy_file(ACIOS_DB_SOURCE, from, 0, 0, 4);
            if (lvm_loglevel <= LVM_LOG_ERROR) {
                LVM_TRACE(LVM_LOG_ERROR, 1647, "copy to %s finished with %d\n", from, copied);
                LVM_TRACE(LVM_LOG_ERROR, 1649, "Renaming %s to %s\n", from, to);
            }
            if (rename(from, to) != 0) {
                ret = -18;
                LVM_TRACE(LVM_LOG_ERROR, 1656, "could not rename: %s to %s, errno %s\n", from, to, strerror(errno));
            } else {
                ret = res_if_solidify_file_positions(to, path, remove);
                LVM_TRACE(LVM_LOG_ERROR, 1663, "solidify returns %d\n", ret);
            }
        }
        if (to != NULL) {
            free(to);
        }
        free(from);
    }
    LVM_TRACE(LVM_LOG_ERROR, 1677, "replication completed with error code %d\n", ret);
    return ret;
}
