#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/statvfs.h>
#include "lvm.h"
#include "lvm_util.h"
#include "md5.h"
#include "res_config.h"
#include "res_env.h"
#include "res_filedb.h"
#include "res_storagedev.h"
#include "tool.h"
#include "tool_persistency.h"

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

static inline void hexdump(const unsigned char *data, int size)
{
    const unsigned char *p = data;
    unsigned char i = 0;

    while (p < data + size) {
        printf("%08lX:  ", (unsigned long)p);
        for (i = 0; i < 16; i++)
            printf("%02X ", p[i]);
        printf("  ");
        for (i = 0; i < 16; i++)
            if (p[i] >= 0x20 && p[i] <= 0xe0)
                printf("%c", p[i]);
            else
                printf(".");
        printf("\n");
        p += i;
    }
}

int res_storagedev_if_mount(res_object_t *obj, int arg)
{
    res_storagedev_t *dev = (res_storagedev_t *)obj;
    res_process_t process;
    int ret = 0;

    if (RES_BADOBJ(obj)) {
        LVM_TRACE(LVM_LOG_ERROR, 243, "invalid ptr passed\n");
        return -22;
    }
    if (!dev->base.info.mounted) {
        int clean = -1;

        res_env_process_init(&process, "MOUNT", 7);
        if (dev->base.callbacks.changing != NULL) {
            res_cb_change_t change = { 0 };

            change.name = dev->base.info.name;
            change.obj = obj;
            dev->base.callbacks.changing(0, 0, &change);
        }
        res_env_process_start(&process, dev->base.info.name);
        res_env_process_next(&process);
        if (dev->retries <= 2 && tool_persistency_exists("check_fsys_", dev->base.info.name) == 0) {
            dev->base.info.state = 2;
            clean = 0;
        } else {
            clean = tool_fsys_check(dev->base.info.device, 3);
        }
        if (clean == 0)
            dev->base.info.state = 2;
        res_env_process_next(&process);
        if (dev->base.info.flags & RES_FLAG_SYMLINK)
            ret = tool_fsys_make_symlink(dev->base.info.device, dev->base.info.path);
        else
            ret = tool_fsys_mount(dev->base.info.device, dev->base.info.path, dev->base.info.flags, 0);
        if (!(dev->base.info.flags & RES_FLAG_NODB) && ret == 0) {
            char config[0x401];
            char pkgdb[0x401];
            struct stat st;
            int tries = 0;

            memset(config, 0, sizeof(config));
            snprintf(config, 0x400, "%s/config.nfm", dev->base.info.path);
            lvm_strip_newlines(config);
            do {
                memset(pkgdb, 0, sizeof(pkgdb));
                tries = 1;
                do {
                    if (tool_assisted_stat_keyword(config, &st, 3, "storagedev mount #2") != 0)
                        ret = -11;
                    else
                        ret = 0;
                    if (ret == -11) {
                        LVM_TRACE(LVM_LOG_ERROR, 361, "Stat failed on %s (err %s), %d retries left\n", config, strerror(errno), tries);
                        if (dev->base.info.flags & RES_FLAG_SYMLINK) {
                            if (tool_assisted_stat_keyword(dev->base.info.path, &st, 3, "storagedev mount #1") != 0) {
                                LVM_TRACE(LVM_LOG_ERROR, 367, "Failed to stat %s too, creating link again\n", dev->base.info.path);
                                tool_fsys_destroy_symlink(dev->base.info.path);
                                tool_fsys_make_symlink(dev->base.info.device, dev->base.info.path);
                            }
                        }
                        sleep(1);
                    }
                } while (ret != 0 && tries--);
                if (ret == 0) {
                    if (loader_config_nfm_read(config, &dev->config) != 0)
                        ret = -12;
                }
                if (ret == -12 || ret == -11) {
                    LVM_TRACE(LVM_LOG_ERROR, 385, "Failed to find healthy configuration file %s\n", config);
                    if ((dev->base.info.flags & RES_FLAG_CREATE) && res_storagedev_if_ctl(obj, RES_CTL_WRITE_ENABLE, NULL) != 0) {
                        if (ret == -12)
                            unlink(config);
                        ret = res_storagedev_init_config_nfm(dev, config);
                        res_storagedev_if_ctl(obj, RES_CTL_WRITE_DISABLE, NULL);
                        if (ret == 0) {
                            if (loader_config_nfm_read(config, &dev->config) != 0)
                                ret = -12;
                        }
                    }
                }
                if (ret == 0) {
                    snprintf(pkgdb, 0x400, "%s/%s", dev->base.info.path, dev->config.pkgpath);
                    lvm_strip_newlines(pkgdb);
                    if (lvm_has_parent_ref(pkgdb)) {
                        ret = -10;
                    } else {
                        if (stat(pkgdb, &st) != 0) {
                            LVM_TRACE(LVM_LOG_ERROR, 427, "Required directory [%s] does not exists, creating\n", pkgdb);
                            if (res_storagedev_if_ctl(obj, RES_CTL_WRITE_ENABLE, NULL) > 0) {
                                mkdir(pkgdb, 0777);
                                res_storagedev_if_ctl(obj, RES_CTL_WRITE_DISABLE, NULL);
                            }
                        }
                        if (stat(pkgdb, &st) == 0) {
                            if (S_ISLNK(st.st_mode)) {
                                LVM_TRACE(LVM_LOG_ERROR, 445, "Attempt to use symlink %s on storagedev\n", pkgdb);
                                ret = -10;
                            }
                        } else {
                            ret = -19;
                        }
                    }
                }
                if (tool_auth_sd(dev->base.info.path, -1, &dev->media) == 0) {
                    LVM_TRACE(LVM_LOG_ERROR, 483, "Loaded authentication data from SD-Card\n");
                    hexdump((unsigned char *)dev->media.data, sizeof(dev->media.data));
                } else {
                    LVM_TRACE(LVM_LOG_ERROR, 488, "SD-Authentication not available\n");
                }
                if (ret == 0) {
                    res_child_args_t args = { pkgdb, obj };

                    dev->base.owner = res_filedb_create("anon_filedb", &args);
                    if (dev->base.owner == NULL) {
                        ret = -8;
                    } else {
                        res_env_process_next(&process);
                        dev->base.owner->ctl(dev->base.owner, 0x8001, (void *)dev->retries);
                        ret = dev->base.owner->mount(dev->base.owner, 0);
                        if (ret != 0) {
                            LVM_TRACE(LVM_LOG_ERROR, 519, "Could not mount file database, result = %d.\n", ret);
                            dev->base.owner->ctl(dev->base.owner, RES_CTL_FREE, NULL);
                            dev->base.owner = NULL;
                        }
                    }
                }
                tries--;
            } while (tries > 0 && ret != 0);
        }
        if (dev->base.callbacks.renamed != NULL) {
            res_cb_change_t change = { 0 };
            int result = 0;

            change.name = dev->base.info.name;
            change.obj = obj;
            change.f00 = ret;
            result = dev->base.callbacks.renamed(0, 0, &change);
            if (ret == 0)
                ret = result;
        }
        res_env_process_stop(&process, ret);
        dev->base.info.mounted = 1;
    }
    return ret;
}

int res_storagedev_if_ctl(res_object_t *obj, int cmd, void *arg)
{
    res_storagedev_t *dev = (res_storagedev_t *)obj;
    int ret;

    if (RES_BADOBJ(obj)) {
        LVM_TRACE(LVM_LOG_ERROR, 573, "invalid ptr passed\n");
        return -6;
    }
    if (res_objbase_check_magic(obj, RES_MAGIC_STORAGEDEV) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 580, "Invalid object type passed.\n");
        return -6;
    }
    switch (cmd) {
    case RES_CTL_DECLARE_BAD:
    case RES_CTL_DECLARE_GOOD:
        if (res_ptr_valid(dev->base.owner))
            dev->base.owner->ctl(dev->base.owner, cmd, NULL);
        break;

    case 7:
        return (int)dev->base.info.device;

    case RES_CTL_GET_INFO: {
        unsigned long long space;
        unsigned long long size;

        if (!res_ptr_valid(arg))
            return -22;
        res_storagedev_if_ctl(obj, 0x1007, &space);
        res_storagedev_if_ctl(obj, 0xb, &size);
        dev->base.info.space = space;
        dev->base.info.size = size;
        strcpy(dev->base.info.owner, dev->base.info.name);
        memcpy(arg, &dev->base.info, sizeof(dev->base.info));
        return 0;
    }

    case 0xb:
        if (arg != NULL) {
            struct statvfs st;

            if (statvfs(dev->base.info.path, &st) == 0) {
                dev->base.info.size = (unsigned long long)st.f_blocks * st.f_bsize;
                *(unsigned long long *)arg = dev->base.info.size;
            }
            return 0;
        }
        break;

    case 0x1007: {
        unsigned long long *size = arg;
        struct statvfs st;

        if (arg != NULL)
            *size = 0;
        if (arg != NULL && size != NULL && statvfs(dev->base.info.path, &st) == 0)
            *size = st.f_bavail * st.f_bsize;
        return 0;
    }

    case 0x5295: {
        md5_state_t md5;

        md5_init(&md5);
        md5_append(&md5, (md5_byte_t *)dev->media.data, sizeof(dev->media.data));
        md5_finish(&md5, dev->digest);
        if (arg != NULL)
            memcpy(arg, dev->digest, sizeof(dev->digest));
        return (int)dev->digest;
    }

    case RES_CTL_GET_NAME:
        if (arg != NULL)
            strcpy(arg, dev->base.info.name);
        return (int)dev->base.info.name;

    case 4:
        if (arg != NULL)
            strcpy(arg, dev->base.info.version);
        return (int)dev->base.info.version;

    case RES_CTL_GET_OWNER:
        if (res_ptr_valid(arg))
            strcpy(arg, dev->base.info.name);
        return (int)dev->base.info.name;

    case RES_CTL_INITIALIZE: {
        char *path;

        ret = -20;
        if (dev->base.owner != NULL) {
            dev->base.owner->ctl(dev->base.owner, RES_CTL_FREE, NULL);
            dev->base.owner = NULL;
        }
        if (res_storagedev_if_ctl(obj, RES_CTL_WRITE_ENABLE, NULL) > 0) {
            path = lvm_join_path(dev->base.info.path, "*");
            if (path != NULL) {
                ret = tool_forced_delete_directory(path);
                free(path);
            } else {
                LVM_TRACE(LVM_LOG_ERROR, 756, "Out of memory, can't allocate directory path\n");
                ret = -8;
            }
            path = lvm_join_path(dev->base.info.path, "config.nfm");
            if (path != NULL) {
                res_storagedev_init_config_nfm(dev, path);
                free(path);
            } else {
                LVM_TRACE(LVM_LOG_ERROR, 769, "Out of memory, can't allocate config.nfm path\n");
                ret = -8;
            }
            path = lvm_join_path(dev->base.info.path, "pkgdb");
            if (path != NULL) {
                mkdir(path, 0777);
            } else {
                LVM_TRACE(LVM_LOG_ERROR, 781, "Out of memory, can't allocate config.nfm path\n");
                ret = -8;
            }
            res_storagedev_if_ctl(obj, RES_CTL_WRITE_DISABLE, NULL);
        }
        if (ret == 0 || ret == -20) {
            res_storagedev_if_dismount(obj);
            ret = res_storagedev_if_mount(obj, 0);
        }
        return ret;
    }

    case RES_CTL_ZAP:
        LVM_TRACE(LVM_LOG_ERROR, 800, "Writeable depth: %d\n", dev->writers);
        if (dev->writers != 0)
            tool_fsys_remount(NULL, dev->base.info.path, dev->base.info.flags & ~RES_FLAG_READONLY, 0);
        else
            tool_fsys_remount(NULL, dev->base.info.path, dev->base.info.flags, 0);
        return 0;

    case RES_CTL_WRITE_ENABLE:
        LVM_TRACE(LVM_LOG_NOTICE, 818, "Writeable Start (%d), %d!\n", dev->base.info.flags & RES_FLAG_READONLY, dev->writers);
        if (dev->base.info.flags & RES_FLAG_READONLY) {
            if (dev->writers == 0) {
                LVM_TRACE(LVM_LOG_ERROR, 826, "Remounting as writeable\n");
                if (tool_fsys_mount(NULL, dev->base.info.path, dev->base.info.flags & ~RES_FLAG_READONLY, 1) == 0)
                    dev->writers++;
            } else {
                dev->writers++;
            }
            return dev->writers;
        }
        return 1;

    case RES_CTL_WRITE_DISABLE:
        LVM_TRACE(LVM_LOG_NOTICE, 855, "Writeable Stop (%d), %d!\n", dev->base.info.flags, dev->writers);
        if (dev->base.info.flags & RES_FLAG_READONLY) {
            if (dev->writers == 1) {
                LVM_TRACE(LVM_LOG_ERROR, 861, "Remounting as read-only\n");
                tool_fsys_mount(NULL, dev->base.info.path, dev->base.info.flags, 1);
            }
            if (dev->writers > 0)
                dev->writers--;
            return dev->writers;
        }
        return 0;

    case RES_CTL_LOCK:
        ret = pthread_mutex_trylock(&dev->mutex);
        if (ret != 0) {
            LVM_TRACE(LVM_LOG_INFO, 883, "resource conflict\n");
            ret = pthread_mutex_lock(&dev->mutex);
            if (ret != 0)
                LVM_TRACE(LVM_LOG_ERROR, 889, "$E error acquiring mutex. report to developer $E\n");
        }
        if (ret == 0)
            dev->locks++;
        return ret;

    case RES_CTL_UNLOCK:
        dev->locks--;
        if (dev->locks < 0) {
            if (arg != NULL)
                LVM_TRACE(LVM_LOG_ERROR, 909, "$E invalid unlock (%s)\n", (char *)arg);
            else
                LVM_TRACE(LVM_LOG_ERROR, 913, "$E invalid unlock (unknown)\n");
        }
        ret = pthread_mutex_unlock(&dev->mutex);
        if (ret != 0)
            LVM_TRACE(LVM_LOG_ERROR, 921, "$E error unlocking mutex. report to developer $E\n");
        return ret;

    case RES_CTL_SET_CALLBACKS:
        if (res_ptr_valid(arg))
            memcpy(&dev->base.callbacks, arg, sizeof(dev->base.callbacks));
        return 0;

    case RES_CTL_FREE: {
        res_cb_create_t create;

        obj->unmount(obj);
        create.name = dev->base.info.name;
        create.obj = obj;
        if (dev->base.callbacks.destroy != NULL)
            dev->base.callbacks.destroy(0, 0, &create);
        pthread_mutex_destroy(&dev->mutex);
        memset(dev, 199, sizeof(*dev));
        free(dev);
        return 0;
    }

    case RES_CTL_GET_PATH:
        return (int)dev->base.info.path;

    case RES_CTL_GET_STATE:
        return dev->base.info.state;

    case RES_CTL_GET_TYPE:
        return dev->base.info.type;

    case 0x8001:
        if (res_ptr_valid(dev->base.owner))
            dev->base.owner->ctl(dev->base.owner, cmd, arg);
        dev->retries = (int)arg;
        break;
    }
    return -1;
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
