#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include "lvm.h"

io_obj_t *io_dir_dev_open(io_dir_t *dir, int oflag) __asm__("FUN_08043000");
int io_dir_dev_close(io_dir_ocb_t *ocb) __asm__("FUN_08043040");
int io_dir_dev_seek(io_dir_ocb_t *ocb, int op, long long *pos) __asm__("FUN_08043060");
int io_dir_dev_read(io_dir_ocb_t *ocb, struct dirent *d, int nbytes) __asm__("FUN_080430c0");
int io_dir_dev_stat(io_dir_ocb_t *ocb, struct stat *st) __asm__("FUN_08043240");
io_dir_t *io_dir_create(void) __asm__("FUN_08043260");
int io_dir_split_first(const char *path, char *name, const char **rest) __asm__("FUN_08043300");
int io_dir_split_dirname(const char *path, char *name) __asm__("FUN_08043340");
io_obj_t *io_dir_find_file(io_dir_t *dir, const char *path, int flags) __asm__("FUN_08043400");
int io_dir_add_file(io_dir_t *root, void *obj, const char *path) __asm__("FUN_08043780");
io_dir_t *io_dir_create_root(void) __asm__("FUN_08043b40");
int io_dir_remove_file(const char *name) __asm__("FUN_08043c00");
io_obj_t *io_dir_open_file(io_dir_t *root, const char *path, int oflag) __asm__("FUN_08043c80");
int io_dir_close_file(io_obj_t *obj) __asm__("FUN_08043d40");

extern int io_dir_num_files __asm__("d_08070940");
extern io_dirent_t *io_dir_files[0x100] __asm__("d_08070944");

io_obj_t *io_dir_dev_open(io_dir_t *dir, int oflag)
{
    io_dir_ocb_t *ocb = calloc(sizeof(*ocb), 1);

    ocb->io = dir->io;
    ocb->dir = dir;
    return &ocb->io;
}

int io_dir_dev_close(io_dir_ocb_t *ocb)
{
    free(ocb);
    return 0;
}

int io_dir_dev_seek(io_dir_ocb_t *ocb, int op, long long *pos)
{
    int ret = 0;

    switch (op) {
    case 1:
        ocb->pos = *pos;
        break;
    case 2:
        *pos = ocb->pos;
        break;
    default:
        ret = -1;
        break;
    }
    return ret;
}

int io_dir_dev_read(io_dir_ocb_t *ocb, struct dirent *d, int nbytes)
{
    io_dir_t *dir = ocb->dir;

    LVM_TRACE(1, 78, "iterator: %d\n", ocb->pos);
    while (ocb->pos < 0x100) {
        if (dir->entries[ocb->pos] != NULL) {
            memset(d, 0, nbytes);
            d->d_ino = (int)dir->entries[ocb->pos]->obj;
            d->d_offset = ocb->pos;
            strcpy(d->d_name, dir->entries[ocb->pos]->name);
            if (d->d_name[0] == 0) {
                d->d_name[0] = '.';
                d->d_name[1] = 0;
                d->d_namelen = 1;
            }
            d->d_namelen = strlen(d->d_name);
            d->d_reclen = d->d_namelen + sizeof(struct dirent) + 1;
            ocb->pos++;
            LVM_TRACE(1, 104, "returning entry, iterator %d, size %d\n", ocb->pos, d->d_reclen);
            return d->d_reclen;
        }
        ocb->pos++;
    }
    errno = -1;
    return -1;
}

int io_dir_dev_stat(io_dir_ocb_t *ocb, struct stat *st)
{
    memcpy(st, &ocb->dir->st, sizeof(*st));
    return 0;
}

io_dir_t *io_dir_create(void)
{
    io_dir_t *dir = calloc(sizeof(*dir), 1);

    if (!LVM_BADPTR(dir)) {
        dir->io.open = (void *)io_dir_dev_open;
        dir->io.close = (void *)io_dir_dev_close;
        dir->io.read = (void *)io_dir_dev_read;
        dir->io.stat = (void *)io_dir_dev_stat;
        dir->io.seek = (void *)io_dir_dev_seek;
        dir->st.st_ino = (int)dir;
        dir->st.st_mode = S_IFDIR | 0777;
        dir->st.st_ctime = dir->st.st_mtime = dir->st.st_atime = time(NULL);
    }
    return dir;
}

int io_dir_split_first(const char *path, char *name, const char **rest)
{
    int i = 0;
    const char *p = path;

    do {
        name[i++] = *p++;
    } while (*p != 0 && *p != '/');
    name[i] = 0;
    *rest = p;
    return 0;
}

int io_dir_split_dirname(const char *path, char *name)
{
    int i;
    int last = -1;
    int len = strlen(path);

    for (i = 0; i < len; i++) {
        if (path[i] == '/')
            last = i;
    }
    if (last > -1) {
        memcpy(name, path, last);
        name[last] = 0;
    } else {
        strcpy(name, ".");
    }
    return 0;
}

io_obj_t *io_dir_find_file(io_dir_t *dir, const char *path, int flags)
{
    char first[0x100];
    char dirname[0x100];
    const char *rest;
    int i;

    io_dir_split_dirname(path, dirname);
    if (*path == 0 || strcmp(".", path) == 0) {
        LVM_TRACE(1, 338, "Directory found!!\n");
        return (io_obj_t *)dir;
    }
    if (strcmp(".", dirname) == 0)
        strcpy(dirname, path);
    for (i = 0; i < 0x100; i++) {
        if (dir->entries[i] != NULL) {
            LVM_TRACE(1, 351, "search see file [%s] search [%s]\n", dir->entries[i]->name, dirname);
            if (strcmp(dir->entries[i]->name, dirname) == 0) {
                if (strcmp(path, dirname) == 0) {
                    LVM_TRACE(1, 357, "Return object [0x%p]\n", dir->entries[i]->obj);
                    return dir->entries[i]->obj;
                }
                io_dir_split_first(path, first, &rest);
                rest++;
                LVM_TRACE(1, 366, "Recursing into %s, searching for %s\n", first, rest);
                return io_dir_find_file((io_dir_t *)dir->entries[i]->obj, rest, 0);
            }
            LVM_TRACE(1, 372, "Skip: [%s] is not [%s]!\n", dir->entries[i]->name, dirname);
        }
    }
    return NULL;
}

int io_dir_add_file(io_dir_t *root, void *obj, const char *path)
{
    char dirname[0x100];
    char first[0x100];
    const char *rest;
    io_dir_t *dir;
    int i;

    io_dir_split_dirname(path, dirname);
    LVM_TRACE(1, 252, "testing dname.. (%p, %s) path: %s\n", dirname, dirname, path);
    if (strcmp(dirname, ".") == 0) {
        for (i = 0; i < 0x100; i++) {
            if (root->entries[i] == NULL) {
                root->entries[i] = calloc(sizeof(io_dirent_t), 1);
                root->entries[i]->obj = obj;
                strcpy(root->entries[i]->name, path);
                LVM_TRACE(1, 264, "Added to root: %s\n", path);
                return 0;
            }
        }
        return -1;
    }
    io_dir_split_first(path, first, &rest);
    rest++;
    LVM_TRACE(2, 279, "building root, basedir %s, remain: %s\n", first, rest);
    dir = (io_dir_t *)io_dir_find_file(root, first, 0);
    if (dir == NULL) {
        LVM_TRACE(2, 287, "subdirectory %s not found, creating\n", first);
        dir = io_dir_create();
        if (dir != NULL)
            io_dir_add_file(root, dir, first);
    }
    LVM_TRACE(1, 296, "adding remainder: %s\n", rest);
    return io_dir_add_file(dir, obj, rest);
}

io_dir_t *io_dir_create_root(void)
{
    io_dir_t *dir = calloc(sizeof(*dir), 1);

    if (!LVM_BADPTR(dir)) {
        dir->io.open = (void *)io_dir_dev_open;
        dir->io.close = (void *)io_dir_dev_close;
        dir->io.read = (void *)io_dir_dev_read;
        dir->io.stat = (void *)io_dir_dev_stat;
        dir->io.seek = (void *)io_dir_dev_seek;
        dir->st.st_ino = (int)dir;
        dir->st.st_mode = S_IFDIR | 0777;
        dir->st.st_ctime = dir->st.st_mtime = dir->st.st_atime = time(NULL);
        io_dir_add_file(dir, dir, ".");
    }
    return dir;
}

int io_dir_remove_file(const char *name)
{
    int i;

    for (i = 0; i < 0x100; i++) {
        if (io_dir_files[i] != NULL && strcmp(io_dir_files[i]->name, name) == 0) {
            free(io_dir_files[i]);
            io_dir_num_files--;
        }
    }
    return 0;
}

io_obj_t *io_dir_open_file(io_dir_t *root, const char *path, int oflag)
{
    io_obj_t *obj;

    LVM_TRACE(1, 388, "filename [%s] %x, strlen %d\n", path, *path, strlen(path));
    if (*path == 0)
        obj = io_dir_find_file(root, ".", 0);
    else
        obj = io_dir_find_file(root, path, 0);
    if (obj == NULL)
        return NULL;
    return obj->open(obj, oflag);
}

int io_dir_close_file(io_obj_t *obj)
{
    if (obj == NULL)
        return 0;
    return obj->close(obj);
}
