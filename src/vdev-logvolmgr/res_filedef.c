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
#include "res_error.h"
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

int res_filedef_if_ctl(res_object_t *obj, int cmd, void *arg)
{
    res_filedef_t *def = (res_filedef_t *)obj;
    int ret;

    if (RES_BADOBJ(obj)) {
        LVM_TRACE(LVM_LOG_ERROR, 44, "invalid ptr passed\n");
        return RES_E_OBJECT;
    }
    if (res_objbase_check_magic(obj, RES_MAGIC_FILEDEF) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 51, "Invalid object type passed.\n");
        return RES_E_OBJECT;
    }
    switch (cmd) {

    case RES_CTL_SET_CALLBACKS:
        if (res_ptr_valid(arg))
            memcpy(&def->base.callbacks, arg, sizeof(def->base.callbacks));
        return 0;

    case 0x4395:
        if (arg != NULL) {
            if (!def->config.has_crc)
                return -11;
            *(int *)arg = def->config.crc_expected;
            return 0;
        }
        return -26;

    case RES_CTL_GET_PATH:
        return (int)def->base.info.path;

    case RES_CTL_GET_STATE:
        return def->base.info.state;

    case RES_CTL_LOCK:
        ret = pthread_mutex_trylock(&def->mutex);
        if (ret != 0) {
            LVM_TRACE(LVM_LOG_INFO, 111, "resource conflict\n");
            ret = pthread_mutex_lock(&def->mutex);
            if (ret != 0)
                LVM_TRACE(LVM_LOG_ERROR, 117, "$E error acquiring mutex. report to developer $E\n");
        }
        if (ret == 0)
            def->locks++;
        return ret;

    case RES_CTL_UNLOCK:
        def->locks--;
        if (def->locks < 0) {
            if (arg != NULL)
                LVM_TRACE(LVM_LOG_ERROR, 137, "$E invalid unlock (%s)\n", (char *)arg);
            else
                LVM_TRACE(LVM_LOG_ERROR, 141, "$E invalid unlock (unknown)\n");
        }
        ret = pthread_mutex_unlock(&def->mutex);
        if (ret != 0)
            LVM_TRACE(LVM_LOG_ERROR, 149, "$E error unlocking mutex. report to developer $E\n");
        return ret;

    case 0x8056:
        def->area_flags = (int)arg;
        return 0;

    case 0x100b:
        return def->links;

    case 0xb:
        if (arg != NULL) {
            *(unsigned long long *)arg = def->config.size + 0x800;
            return 0;
        }
        break;

    case 4:
        if (arg != NULL)
            strcpy(arg, def->base.info.version);
        return (int)def->base.info.version;

    case RES_CTL_GET_NAME:
        if (arg != NULL)
            strcpy(arg, def->base.info.name);
        return (int)def->base.info.name;

    case RES_CTL_ACTIVATE: {
        char *path;
        int ret = -22;

        path = lvm_join_path(arg, def->config.target);
        if (path != NULL && def->base.info.state == 2) {
            path = lvm_join_path(arg, basename(def->target_path));
            ret = -8;
            if (path != NULL) {
                LVM_TRACE(LVM_LOG_ERROR, 194, "Linking from %s to %s\n", def->target_path, path);
                def->links++;
                tool_fsys_make_symlink(def->target_path, path);
                free(path);
                ret = 0;
            }
        }
        return ret;
    }

    case RES_CTL_THOROUGH_CHECK:
        ret = res_filedef_check_integrity(def, 3);
        if (ret != 0) {
            LVM_TRACE(LVM_LOG_ERROR, 221, "file definition %s failed thorough check\n", def->base.info.name);
            def->base.info.state = 3;
        }
        return ret;

    case RES_CTL_QUICK_CHECK:
        ret = res_filedef_check_integrity(def, 0x40);
        if (ret == -16 || ret == -19 || ret == -18) {
            LVM_TRACE(LVM_LOG_ERROR, 238, "file definition %s failed quick check\n", def->base.info.name);
            def->base.info.state = 3;
        }
        return ret;

    case RES_CTL_WRITE_ENABLE:
    case RES_CTL_WRITE_DISABLE:
        if (def->base.owner != NULL)
            return def->base.owner->ctl(def->base.owner, cmd, arg);
        break;

    case 0xb001:
        def->base.owner = arg;
        return 0;

    case RES_CTL_DEACTIVATE: {
        struct stat st;
        char *path;

        ret = 0;
        if (arg != NULL) {
            path = lvm_join_path(arg, def->config.target);
            if (path == NULL) {
                ret = -8;
            } else if (stat(path, &st) == 0 && def->links > 0) {
                path = lvm_join_path(arg, basename(def->target_path));
                if (path != NULL) {
                    tool_fsys_destroy_symlink(path);
                    free(path);
                }
            }
        }
        if (def->links > 0)
            def->links--;
        return ret;
    }

    case RES_CTL_GET_REFCOUNT:
        return def->refs;

    case RES_CTL_GET_TYPE:
        return LVM_TPE_FILEDEF;

    case RES_CTL_GET_INFO: {
        unsigned long long size = 0;
        const char *owner = (const char *)res_filedef_if_ctl(obj, RES_CTL_GET_OWNER, NULL);

        if (res_ptr_valid(owner))
            strncpy(def->base.info.owner, owner, sizeof(def->base.info.owner) - 1);
        strncpy(def->base.info.version, def->config.type, sizeof(def->base.info.version) - 1);
        strncpy(def->base.info.kind, def->config.description, sizeof(def->base.info.kind) - 1);
        def->base.info.type = obj->type;
        res_filedef_if_ctl(obj, 0xb, &size);
        def->base.info.size = size;
        if (arg != NULL)
            memcpy(arg, &def->base.info, sizeof(def->base.info));
        return 0;
    }

    case 0x8053: {
        int ok = 0;
        int i;

        if (!def->dbc_running)
            return -1;
        ret = -8;
        if (def->area_count == 0) {
            def->area[0] = calloc(0x402, 1);
            if (def->area[0] != NULL) {
                def->area_count++;
                snprintf(def->area[0], 0x400, "/mnt/lvm/areas/%p.%s", def, def->base.info.name);
                def->area[1] = calloc(0x402, 1);
                def->area_count++;
                if (def->area[1] != NULL) {
                    snprintf(def->area[1], 0x400, "%s/%s", def->area[0], basename(def->path));
                    tool_fsys_make_symlink(def->path, def->area[1]);
                }
                def->area[2] = calloc(0x402, 1);
                def->area_count++;
                if (def->area[2] != NULL) {
                    def->area[3] = calloc(0x402, 1);
                    def->area_count++;
                }
                if (def->area[3] != NULL && def->area[2] != NULL && def->area[1] != NULL) {
                    if (res_env_test_global(0x400000) != 0 || (def->area_flags & 1)) {
                        snprintf(def->area[2], 0x400, "%s/%s", def->area[0], def->config.target);
                        snprintf(def->area[3], 0x400, "%s/%s.%s", def->area[0], def->config.target, "dbc");
                        tool_fsys_make_symlink(def->target_path, def->area[2]);
                    } else {
                        snprintf(def->area[2], 0x400, "%s/%s.%s", def->area[0], def->config.target, "dbc");
                        snprintf(def->area[3], 0x400, "%s/%s", def->area[0], def->config.target);
                        tool_fsys_make_symlink(def->dbc_path, def->area[2]);
                    }
                    ok = 1;
                }
            }
            LVM_TRACE(LVM_LOG_ERROR, 399, "Special area summary:\n");
            for (i = 0; i < def->area_count; i++) {
                if (res_ptr_valid(def->area[i]))
                    LVM_TRACE(LVM_LOG_ERROR, 405, "Path %d: %s\n", i, def->area[i]);
                else
                    LVM_TRACE(LVM_LOG_ERROR, 409, "Path %d: INVALID\n", i);
            }
if (res_ptr_valid(arg))
                strcpy(arg, def->area[0]);
        }
        if (ok)
            return 0;
        return -8;
    }

    case RES_CTL_GET_DIGEST:
        if (arg != NULL)
            memcpy(arg, def->config.md5, 16);
        return (int)def->config.md5;

    case 0x8054: {
        int i;

        if (def->dbc_running) {
            for (i = 0; i < def->area_count; i++) {
                if (def->area[i] != NULL) {
                    if (i > 0 && i != 3)
                        tool_fsys_destroy_symlink(def->area[i]);
                    free(def->area[i]);
                }
            }
        }
        def->area_count = 0;
        return 0;
    }

    case 0x8058:
        if (!def->dbc_running)
            return 0;
        if (arg != NULL)
            strcpy(arg, def->dbc_path);
        return (int)def->dbc_path;

    case 0x8055:
        if (def->dbc_running && arg != NULL) {
            strcpy(arg, def->area[2]);
            return (int)def->area[2];
        }
        return 0;

    case 0x8001:
        def->check_level = (int)arg;
        return 0;

    case 0x8057:
        if (def->dbc_running && arg != NULL) {
            strcpy(arg, basename(def->area[3]));
            return (int)basename(def->area[3]);
        }
        return 0;

    case 0x1002:
        if (def->refs > 0)
            def->refs--;
        return def->refs;

    case 0x1009:
        res_filedef_if_ctl(obj, RES_CTL_GET_INFO, NULL);
        return (int)def->base.info.kind;

    case RES_CTL_GET_OWNER:
        if (res_ptr_valid(def->base.owner))
            return def->base.owner->ctl(def->base.owner, RES_CTL_GET_OWNER, arg);
        if (res_ptr_valid(arg))
            return (int)strcpy(arg, def->base.info.name);
        return (int)def->base.info.name;

    case 0x4352:
        return (int)def->target_path;

    case 7:
        if (arg != NULL)
            strcpy(arg, def->base.info.path);
        return (int)def->base.info.path;

    case 0x1010:
        if (arg != NULL)
            strcpy(arg, def->path);
        return (int)def->path;

    case 0x1001:
        def->refs++;
        return 0;

    case RES_CTL_FILEDEF_RECALC:
        def->refs = 0;
        return 0;

    case RES_CTL_DESTROY:
        obj->unmount(obj);
        ret = -20;
        if (res_filedef_if_ctl(obj, RES_CTL_WRITE_ENABLE, NULL) > 0) {
            ret = res_filedef_remove(def);
            res_filedef_if_ctl(obj, RES_CTL_WRITE_DISABLE, NULL);
        }
        return ret;

    case RES_CTL_FREE: {
        char *name = def->base.info.name;
        res_cb_create_t create;

        obj->unmount(obj);
        create.name = name;
        create.obj = obj;
        def->base.callbacks.destroy(0, 0, &create);
        if (res_ptr_valid(def->base.owner))
            def->base.owner->ctl(def->base.owner, 0xc, obj);
        res_config_free_filedef(&def->config);
        pthread_mutex_destroy(&def->mutex);
        memset(def, 0xa5, sizeof(*def));
        free(def);
        return 0;
    }
    }
    return -1;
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
