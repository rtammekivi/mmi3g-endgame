#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "logfile.h"
#include "mc_log.h"

extern unsigned int mc_log_size __asm__("d_080602c0");

int log_check_wrap(logfile_t *log) __asm__("FUN_08049ce0");
int log_find_end(logfile_t *log) __asm__("FUN_08049a60");

int log_open(logfile_t *log, const char *path, unsigned int size)
{
    struct stat st;
    int exists = 0;
    unsigned int blocks;
    int err;
    int valid;
    int ret = -1;

    log_set_path(log, path);
    log->max_size = size / log->block_size * log->block_size;
    if (log->block_size * 999999 < log->max_size) {
        mc_print(0, "WARNING Maximum possible size of logfile is %d, correcting to this value\n",
                 log->block_size * 999999);
        log->max_size = log->block_size * 999999;
    }
    log->fd = open(log->path, O_RDWR | O_CREAT | O_EXCL | 0x20, 0644);
    if (log->fd < 0) {
        exists = 1;
        err = errno;
        if (err != EEXIST) {
            if (log->flags >> 25 & 1) {
                mc_print(0, "Can't open logfile %s:%s\n", log->path, strerror(err));
                log->flags ^= 0x2000000;
            }
            return -1;
        }
    } else {
        mc_print(0, "Logfile created\n");
        log->flags |= 0x2000000;
        log_index_open(log);
        log_index_write(log);
    }
    log->file_size = 0;
    log->offset = 0;
    log->block_no = 0;
    if (exists) {
        log->fd = open(log->path, O_RDWR | 0x20, 0644);
        if (log->fd < 0) {
            mc_print(0, "Can't open existing logfile: %s\n", strerror(errno));
            log->flags |= 0x1000000;
            return -1;
        }
        if (fstat(log->fd, &st) < 0) {
            mc_print(0, "Can't stat existing logfile: %s\n", strerror(errno));
            log->flags |= 0x1000000;
            close(log->fd);
            if (log->flags >> 25 & 1)
                log->flags ^= 0x2000000;
            log->fd = -1;
            return ret;
        }
        log->file_size = st.st_size;
        if (log->file_size % log->block_size != 0)
            mc_print(0, "WARNING Current size %d of logfile is not multiple of blocksize %d! Correcting ..\n",
                     log->file_size, log->block_size);
        if (log->file_size > 512 * 999999)
            mc_print(0, "WARNING Maximum possible size of logfile is %d, correcting to this value\n", 512 * 999999);
    }
    mc_print(0, "%s, curr_size %d bytes, max_size %d bytes\n", log->path, log->file_size, log->max_size);
    if (log->file_size != log->max_size) {
        blocks = log_disk_free(log->fd);
        if (log->file_size < log->max_size && (log->max_size - log->file_size) / log->block_size > blocks) {
            log->max_size = log->block_size * blocks + log->file_size;
            if (log->max_size < 512) {
                mc_print(0, "No disk freespace!\n");
                log->flags |= 0x1000000;
                close(log->fd);
                if (log->flags >> 25 & 1)
                    log->flags ^= 0x2000000;
                log->fd = -1;
                return ret;
            }
            mc_log_size = log->max_size;
        }
        if (log->file_size > log->max_size)
            mc_print(0, "WARNING Truncating Logfile from %d to %d bytes, possible data loss\n", log->file_size,
                     log->max_size);
        MC_DEBUG(1, 0x20000, "setting file size with ftruncate(%d, %d)\n", log->fd, log->max_size);
        if (ftruncate(log->fd, log->max_size) == -1) {
            mc_print(0, "multicored: ERROR setting file size: %s\n", strerror(errno));
            log->flags |= 0x1000000;
            close(log->fd);
            if (log->flags >> 25 & 1)
                log->flags ^= 0x2000000;
            log->fd = -1;
            return ret;
        }
        MC_DEBUG(1, 0x20000, "preset logfile size to %d bytes (size was %d bytes)\n", log->max_size, log->file_size);
    }
    log->size = log->file_size = log->max_size;
    if (exists) {
        valid = 1;
        if (log_index_open(log) < 0) {
            valid = 0;
        } else if (log_check_wrap(log) != 0) {
            mc_print(0, "logfile was not closed in last session (blockno==%d)\n", log->last_block);
            valid = 0;
        }
        if (valid) {
            log->offset = log->last_offset + log->block_size;
            log->block_no = log->last_block + 1;
        } else {
            log->offset = log_find_end(log);
            log_index_write(log);
        }
        if (lseek(log->fd, log->offset, SEEK_SET) < 0) {
            mc_print(0, "lseek in open: %s\n", strerror(errno));
            log->flags |= 0x1000000;
            close(log->fd);
            log->fd = -1;
            return -1;
        }
        MC_DEBUG(0, 0x20000, "open   %08x block %08x\n", log->offset, log->block_no);
    }
    log->flags = 0x2000000;
    mc_print(0, "Logfile open and ready\n");
    return 0;
}
