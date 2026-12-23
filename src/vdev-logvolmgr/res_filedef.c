#include <errno.h>
#include <fcntl.h>
#include <libgen.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "lvm_util.h"
#include "md5.h"
#include "res_config.h"
#include "res_env.h"
#include "res_filedef.h"
#include "tool.h"
#include "tool_dbc.h"
#include "tool_persistency.h"

extern res_create_t res_filedef_on_create __asm__("d_0807011c");

int res_filedef_check_chunk(int fd, off64_t offset, const void *digest, long long size)
{
    md5_state_t state;
    unsigned char *buf = malloc(0x10000);
    long long left = size;
    int ret = 0;
    int n;

    if (RES_BADOBJ(digest)) {
        if (buf != NULL)
            free(buf);
        return -22;
    }
    md5_init(&state);
    if (buf != NULL) {
        if (lseek64(fd, offset, SEEK_SET) != -1) {
            while (left != 0) {
                n = tool_assisted_read(fd, left > 0x10000 ? 0x10000 : left, buf);
                LVM_TRACE(LVM_LOG_INFO, 792, "data read: %d\n", n);
                if (n > -1) {
                    md5_append(&state, buf, n);
                    left -= n;
                    if (left < 0)
                        left = 0;
                } else {
                    ret = -18;
                }
                if (n == 0 || n == -1)
                    break;
            }
            if (left == 0)
                n = 0;
            if (ret == 0 && n == 0) {
                unsigned char md5[0x12] = { 0 };

                md5_finish(&state, md5);
                if (memcmp(md5, digest, 16) != 0) {
                    LVM_TRACE(LVM_LOG_ERROR, 825, "Chunk check failed.\n");
                    ret = -16;
                } else {
                    LVM_TRACE(LVM_LOG_ERROR, 830, "Chunk check passed.\n");
                }
            }
            if (ret == -18)
                LVM_TRACE(LVM_LOG_ERROR, 836, "Error reading from file\n");
        }
        free(buf);
    }
    return ret;
}

char *res_filedef_alloc_filename(res_filedef_t *def, const char *name)
{
    char *dir;
    char *path;

    if (RES_BADOBJ(def) || RES_BADOBJ(name))
        return NULL;
    dir = strdup(def->path);
    if (dir != NULL) {
        path = lvm_join_path(dirname(dir), name);
        if (path == NULL) {
            LVM_TRACE(LVM_LOG_ERROR, 871, "Error, could not allocate path names\n");
            free(dir);
            return NULL;
        }
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 878, "Error, could not copy path name\n");
        free(dir);
        return NULL;
    }
    free(dir);
    return path;
}

int res_filedef_check_authentication(res_filedef_t *def, const char *path)
{
    unsigned char digest[0x10];
    unsigned char media[0x10];
    unsigned char expected[0x10];
    char hex[3];
    long long size;
    int ret = -1;
    int fd;
    int i;

    if (RES_BADOBJ(def) || RES_BADOBJ(path))
        return -22;
    if (strlen(def->config.authentication) < 32) {
        LVM_TRACE(LVM_LOG_ERROR, 903, "Insufficient authentication information.\n");
        def->base.info.checks = 0;
        return -31;
    }
    def->base.info.checks = 4;
    fd = open(path, O_RDONLY);
    if (fd > -1) {
        memset(digest, 0, sizeof(digest));
        memset(media, 0, sizeof(media));
        memset(expected, 0, sizeof(expected));
        for (i = 0; i < 32; i += 2) {
            hex[0] = def->config.authentication[i];
            hex[1] = def->config.authentication[i + 1];
            hex[2] = '\0';
            expected[i >> 1] = strtol(hex, NULL, 16);
        }
        ret = def->base.owner->ctl(def->base.owner, RES_CTL_LOCK, (void *)__FUNCTION__);
        if (ret == 0) {
            if (def->base.owner->ctl(def->base.owner, 0x5295, media) == 0 || def->base.owner->ctl(def->base.owner, 0x5295, media) == -1) {
                ret = -4;
            } else {
                for (i = 0; i < 16; i++)
                    digest[i] = expected[i] ^ media[i];
                size = def->config.auth_size;
                if (def->config.size < size)
                    size = def->config.size;
                LVM_TRACE(LVM_LOG_ERROR, 961, "Checking %lld bytes\n", size);
                ret = res_filedef_check_chunk(fd, 0, digest, size);
                if (ret == -16 || ret == -18)
                    def->base.info.checks |= 1;
            }
        }
        close(fd);
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 974, "Could not open %s\n", path);
        ret = -19;
    }
    if (ret == -19 || ret == -18 || ret == -1)
        def->base.info.checks |= 2;
    if (ret != 0)
        LVM_TRACE(LVM_LOG_ERROR, 987, "Authentication failed!\n");
    return ret;
}

int res_filedef_check_partial_integrity(res_filedef_t *def, char mode, int amount, int count, char **digests)
{
    char *path;
    int fd;
    long long step;
    long long offset;
    int whole;
    long long chunk;
    long long fsize;
    int ret = 0;
    int i;

    if (digests == NULL)
        return -22;
    path = res_filedef_alloc_filename(def, def->config.target);
    if (path != NULL) {
        fd = open(path, O_RDONLY);
        if (fd != -1) {
            offset = 0;
            whole = 0;
            fsize = lseek64(fd, 0, SEEK_END);
            lseek64(fd, 0, SEEK_SET);
            if (mode == 'b')
                chunk = amount * 1024;
            else if (mode == 'p')
                chunk = fsize * amount / 100;
            else
                chunk = 1024;
            step = (fsize - chunk) / (count - 1);
            if (chunk * count > fsize || step < 0) {
                whole = 1;
                chunk = fsize;
            }
            LVM_TRACE(LVM_LOG_ERROR, 1054, "fsize: %lld, f_step: %lld, f_chunk: %lld\n", fsize, step, chunk);
            ret = res_filedef_check_chunk(fd, 0, digests[0], chunk);
            if (!whole) {
                for (i = 1; i < count && ret == 0; i++) {
                    offset += step;
                    ret = res_filedef_check_chunk(fd, offset, digests[i], chunk);
                }
            }
            close(fd);
        }
        if (path != NULL)
            free(path);
    }
    return ret;
}

int res_filedef_check_three_chunks(res_filedef_t *def, int kbytes, int count, char **digests)
{
    unsigned long long chunk;
    unsigned long long fsize;
    unsigned long long middle;
    unsigned long long end;
    int whole;
    int ret = 0;
    char *path;
    int fd;

    if (count != 3)
        return -16;
    path = res_filedef_alloc_filename(def, def->config.target);
    if (path != NULL) {
        fd = open(path, O_RDONLY);
        if (fd != -1) {
            fsize = lseek(fd, 0, SEEK_END);
            middle = fsize / 2;
            chunk = kbytes * 1024;
            end = fsize - chunk - 1;
            whole = 0;
            if (def->config.size < chunk) {
                whole = 1;
                chunk = fsize;
            }
            ret = res_filedef_check_chunk(fd, 0, digests[0], chunk);
            if (!whole) {
                if (ret == 0) {
                    ret = res_filedef_check_chunk(fd, middle, digests[1], chunk);
                    if (ret == 0)
                        ret = res_filedef_check_chunk(fd, end, digests[2], chunk);
                }
            }
            close(fd);
        }
        if (path != NULL)
            free(path);
    }
    return ret;
}

int res_filedef_remove(res_filedef_t *def)
{
    char *path;

    if (RES_BADOBJ(def))
        return -22;
    path = lvm_join_path(def->base.info.path, def->config.target);
    if (path != NULL) {
        LVM_TRACE(LVM_LOG_NOTICE, 664, "Deleting file %s\n", path);
        if (unlink(path) != 0)
            LVM_TRACE(LVM_LOG_NOTICE, 667, "Could not delete %s (errno=%d), removing anyway\n", path, errno);
        tool_persistency_kill_file_bag("integrity_check", path, def->config.size);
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

int res_filedef_check_dbc(res_filedef_t *def)
{
    struct stat st;
    int pid;
    int ret;

    if (RES_BADOBJ(def))
        return -22;
    if (res_filedef_check_unclean(def) != 0)
        return -19;
    if (tool_assisted_stat_keyword(def->target_path, &st, 1, "dbc check #1") != 0) {
        char suffix[] = ".dbc";

        LVM_TRACE(LVM_LOG_DEBUG, 1624, "File not found. Will attempt to discover DBC file\n");
        if (strlen(def->target_path) + strlen(suffix) > 0x400)
            return -8;
        strcpy(def->dbc_path, def->target_path);
        strcat(def->dbc_path, suffix);
        LVM_TRACE(LVM_LOG_ERROR, 1634, "DBC file name: %s\n", def->dbc_path);
        if (tool_assisted_stat_keyword(def->dbc_path, &st, 1, "dbc check #2") == 0)
        {
            pid = tool_dbc_instantiate_file(def->dbc_path);
            if (pid != -1) {
                def->dbc_running = -1;
                def->dbc_pid = pid;
                if (tool_assisted_stat_keyword(def->target_path, &st, 4, "dbc check #3") == 0)
                    LVM_TRACE(LVM_LOG_ERROR, 1650, "Okay, file found. Proceeding.\n");
                return 0;
            }
        }
    }
    return -19;
}

int res_filedef_if_mount(res_object_t *obj, int arg)
{
    res_filedef_t *def = (res_filedef_t *)obj;
    res_process_t process;
    res_cb_change_t change;
    char *path;
    char *dir;
    int checks;
    int ret = 0;
    int res;

    if (RES_BADOBJ(obj))
        return -22;
    if (!def->base.info.mounted) {
        res_env_process_init(&process, "LOADFILEDEF", 3);
        res_env_process_start(&process, def->path);
        if (def->base.callbacks.changing != NULL) {
            memset(&change, 0, sizeof(change));
            change.name = def->base.info.name;
            def->base.callbacks.changing(0, 0, &change);
        }
        res_env_process_next(&process);
        ret = res_config_read_filedef(def->path, &def->config);
        if (ret == 0) {
            checks = 0;
            strncpy(def->base.info.name, def->config.name, sizeof(def->base.info.name) - 1);
            if (!lvm_has_parent_ref(def->config.name) && !lvm_has_parent_ref(def->config.target)) {
                dir = strdup(def->path);
                res_env_process_next(&process);
                path = NULL;
                if (dir != NULL) {
                    path = lvm_join_path(dirname(dir), def->config.target);
                    free(dir);
                }
                if (path != NULL) {
                    strncpy(def->target_path, path, 0x400);
                    free(path);
                } else {
                    def->target_path[0] = '\0';
                }
                res_filedef_check_dbc(def);
                LVM_TRACE(LVM_LOG_ERROR, 1746, "commencing file integrity check on %s\n", def->config.target);
                if (def->check_level < 0)
                    def->check_level = 3;
                if (def->check_level > 0)
                    checks = 0x10;
                if (def->check_level > 1)
                    checks |= 0x20;
                if (def->check_level > 2)
                    checks |= 0x4b;
                if (def->check_level > 3)
                    checks = (checks & ~8) | 4;
                if (def->check_level > 4)
                    checks &= ~0x40;
                if (res_filedef_check_integrity(def, checks) == 0)
                    def->base.info.state = 2;
                else
                    def->base.info.state = 3;
                res_filedef_check_authentication(def, def->target_path);
                if (res_env_aborted())
                    ret = -21;
                else
                    def->base.info.mounted = -1;
            } else {
                ret = -10;
                def->base.info.state = 3;
            }
        }
        if (def->base.callbacks.renamed != NULL) {
            memset(&change, 0, sizeof(change));
            change.name = def->base.info.name;
            change.obj = obj;
            change.f00 = ret;
            res = def->base.callbacks.renamed(0, 0, &change);
            if (ret == 0)
                ret = res;
        }
        res_env_process_stop(&process, ret);
    }
    return ret;
}

int res_filedef_if_dismount(res_object_t *obj)
{
    res_filedef_t *def = (res_filedef_t *)obj;

    if (def->base.info.mounted) {
        if (def->base.callbacks.idle != NULL) {
            res_cb_change_t change = { 0 };

            change.name = def->base.info.name;
            change.obj = obj;
            ((res_event_t)def->base.callbacks.idle)(0, 0, &change);
        }
        if (def->dbc_running)
            tool_dbc_terminate(def->dbc_pid);
        if (def->base.callbacks.changed != NULL) {
            res_cb_change_t change = { 0 };

            change.name = def->base.info.name;
            change.obj = obj;
            def->base.callbacks.changed(0, 0, &change);
        }
        def->base.info.mounted = 0;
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
        def->check_level = -1;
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
