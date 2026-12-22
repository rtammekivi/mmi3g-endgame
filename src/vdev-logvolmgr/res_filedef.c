#include <errno.h>
#include <libgen.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_filedef.h"
#include "tool.h"
#include "tool_persistency.h"

extern res_create_t res_filedef_on_create __asm__("d_0807011c");

int res_filedef_remove(res_filedef_t *def)
{
    char *path;

    if (RES_BADOBJ(def))
        return -22;
    path = lvm_join_path(def->base.info.path, def->target);
    if (path != NULL) {
        LVM_TRACE(LVM_LOG_NOTICE, 664, "Deleting file %s\n", path);
        if (unlink(path) != 0)
            LVM_TRACE(LVM_LOG_NOTICE, 667, "Could not delete %s (errno=%d), removing anyway\n", path, errno);
        tool_persistency_kill_file_bag("integrity_check", path, def->checksum);
        free(path);
    }
    LVM_TRACE(LVM_LOG_INFO, 674, "Removing file definition %s\n", def->path);
    if (unlink(def->path) != 0)
        LVM_TRACE(LVM_LOG_NOTICE, 677, "Could not remove file definition %s\n", def->path);
    if (tool_forced_delete_directory(def->base.info.path) != 0)
        LVM_TRACE(LVM_LOG_NOTICE, 680, "Could not remove file definition directory %s\n", def->base.info.path);
    if (access(def->base.info.path, R_OK) == 0)
        return -20;
    return 0;
}

int res_filedef_check_unclean(res_filedef_t *def)
{
    struct stat st;
    char *path;
    char *dir;

    if (RES_BADOBJ(def))
        return -22;
    dir = strdup(def->path);
    if (dir != NULL) {
        path = lvm_join_path(dirname(dir), "lvm.unclean");
        if (path != NULL) {
            if (stat(path, &st) == 0)
                return -1;
            free(path);
        }
        free(dir);
    }
    return 0;
}

res_object_t *res_filedef_create(const char *name, const res_child_args_t *args)
{
    pthread_mutexattr_t attr;
    res_filedef_t *def;
    char *path;

    def = (res_filedef_t *)res_objbase_create(res_filedef_if_mount, res_filedef_if_dismount, res_filedef_if_ctl, sizeof(*def));
    if (def != NULL) {
        res_cb_create_t create = { 0 };

        create.obj = &def->base.obj;
        pthread_mutexattr_init(&attr);
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(&def->mutex, &attr);
        strncpy(def->base.info.name, name, sizeof(def->base.info.name) - 1);
        strncpy(def->path, args->path, sizeof(def->path) - 1);
        path = strdup(args->path);
        if (path != NULL) {
            strncpy(def->base.info.path, dirname(path), sizeof(def->base.info.path) - 1);
            free(path);
        } else {
            strncpy(def->base.info.path, "##INVALID##", sizeof(def->base.info.path) - 1);
        }
        def->base.obj.type = LVM_TPE_FILEDEF;
        def->base.obj.magic = RES_MAGIC_FILEDEF;
        def->f12f8 = -1;
        if (args->owner != NULL)
            def->base.obj.ctl(&def->base.obj, 0xb001, args->owner);
        create.name = def->base.info.name;
        if (res_filedef_on_create != NULL)
            res_filedef_on_create(0, 0, &create);
    }
    return &def->base.obj;
}

int res_filedef_init(res_create_t create)
{
    res_filedef_on_create = create;
    return 0;
}
