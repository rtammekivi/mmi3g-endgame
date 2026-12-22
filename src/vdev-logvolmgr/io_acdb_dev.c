#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <time.h>
#include "lvm.h"

typedef struct io_acdb {
    io_obj_t io;
    int line;
    int index;
    int f24;
    struct stat st;
} io_acdb_t;

io_obj_t *io_acdb_dev_open(io_acdb_t *p_ioacdb, int oflag) __asm__("FUN_08054c40");
int io_acdb_dev_close(io_acdb_t *p_ioacdb) __asm__("FUN_08054d80");
int io_acdb_dev_seek(io_acdb_t *p_ioacdb, int op, long long *pos) __asm__("FUN_08054da0");
int io_acdb_dev_read(io_acdb_t *p_ioacdb, char *buf, int nbytes) __asm__("FUN_08054e40");
int io_acdb_dev_stat(io_acdb_t *p_ioacdb, struct stat *p_stat) __asm__("FUN_08055340");
int io_acdb_dev_add(const char *path) __asm__("FUN_080553e0");

io_obj_t *io_acdb_dev_open(io_acdb_t *p_ioacdb, int oflag)
{
    io_acdb_t *p_nioacdb;

    if (p_ioacdb == NULL)
        return NULL;
    p_nioacdb = calloc(sizeof(*p_nioacdb), 1);
    if (p_nioacdb != NULL) {
        LVM_TRACE(LVM_LOG_TRACE, 54, "iotrc: called (p_ioacdb @ 0x%p, p_nioacdb @ 0x%p)\n", p_ioacdb, p_nioacdb);
        LVM_TRACE(LVM_LOG_TRACE, 55, "iotrc: stat @ 0x%p\n", p_ioacdb->io.stat);
        *p_nioacdb = *p_ioacdb;
        LVM_TRACE(LVM_LOG_TRACE, 62, "iotrc: stat @ 0x%p, %d, %d\n", p_nioacdb->io.stat, offsetof(io_obj_t, stat),
                  offsetof(io_acdb_t, io.stat));
        return &p_nioacdb->io;
    }
    LVM_TRACE(LVM_LOG_ERROR, 66, "error allocating acios_db control structure\n");
    return NULL;
}

int io_acdb_dev_close(io_acdb_t *p_ioacdb)
{
    if (p_ioacdb == NULL)
        return EINVAL;
    free(p_ioacdb);
    return 0;
}

int io_acdb_dev_seek(io_acdb_t *p_ioacdb, int op, long long *pos)
{
    int ret = 0;

    if (p_ioacdb == NULL)
        return EINVAL;
    switch (op) {
    case 1:
        p_ioacdb->line = *pos;
        break;
    case 2:
        *pos = p_ioacdb->line;
        break;
    case 3:
        *pos = p_ioacdb->st.st_size = 500;
        break;
    default:
        ret = -1;
        break;
    }
    return ret;
}

int io_acdb_dev_stat(io_acdb_t *p_ioacdb, struct stat *p_stat)
{
    if (p_ioacdb == NULL || p_stat == NULL)
        return EINVAL;
    LVM_TRACE(LVM_LOG_TRACE, 302, "iotrc: dir_stat called, p_ioacdb = 0x%p, p_stat = 0x%p!\n", p_ioacdb, p_stat);
    p_ioacdb->st.st_size = 512;
    *p_stat = p_ioacdb->st;
    return 0;
}

int io_acdb_dev_add(const char *path)
{
    io_acdb_t *p_nioacdb = calloc(sizeof(*p_nioacdb), 1);

    if (!LVM_BADPTR(p_nioacdb)) {
        p_nioacdb->io.open = (void *)io_acdb_dev_open;
        p_nioacdb->io.close = (void *)io_acdb_dev_close;
        p_nioacdb->io.read = (void *)io_acdb_dev_read;
        p_nioacdb->io.stat = (void *)io_acdb_dev_stat;
        p_nioacdb->io.seek = (void *)io_acdb_dev_seek;
        p_nioacdb->st.st_ino = (int)p_nioacdb;
        p_nioacdb->st.st_mode = S_IFCHR | 0666;
        p_nioacdb->st.st_blocks = 1;
        p_nioacdb->st.st_mtime = p_nioacdb->st.st_atime = time(NULL);
        p_nioacdb->st.st_dev = 255;
    }
    LVM_TRACE(LVM_LOG_ERROR, 335, "Invoking io_dir_add_file, path: %s, newfile at %p, rootdir at 0x%p\n", path, p_nioacdb,
              io_root);
    return io_dir_add_file(io_root, p_nioacdb, path);
}
