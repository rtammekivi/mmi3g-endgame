#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "logfile.h"
#include "mc_log.h"

extern int mc_exiting __asm__("d_08060364");

int log_toggle_open(logfile_t *log) __asm__("FUN_08048ce0");
int log_toggle_rename(logfile_t *log) __asm__("FUN_08048f40");
int log_toggle(logfile_t *log) __asm__("FUN_08049140");
int log_check_wrap(logfile_t *log) __asm__("FUN_08049ce0");

int log_index_open(logfile_t *log)
{
    unsigned int index[3] = { 0, 0, 0 };
    char path[0x100];
    unsigned int offset;
    unsigned int block;
    unsigned int *p;

    snprintf(path, sizeof(path), "%sLOGFILE.INDEX", log->dir);
    MC_DEBUG(2, 0x20000, "opening index file %s\n", path);
    log->index_fd = open(path, O_RDWR | O_CREAT | O_EXCL | 0x20, 0644);
    if (log->index_fd >= 0) {
        mc_print(0, "Logfile index created\n");
        log->last_offset = 0;
        log->last_block = 0;
        return 0;
    }
    if (errno == EEXIST) {
        log->index_fd = open(path, O_RDWR | 0x20, 0644);
        if (log->index_fd < 0) {
            mc_print(0, "Can't open existing logfile index: %s\n", strerror(errno));
            return -1;
        }
        if (read(log->index_fd, index, 8) != 8) {
            mc_print(0, "Reading logfile index FAILED: %s\n", strerror(errno));
            return -1;
        }
        p = index;
        offset = *p++;
        block = *p;
        log->last_offset = ntohl(offset);
        log->last_block = ntohl(block);
        MC_DEBUG(0, 0x20000,
                 "got from index file :%02x %02x %02x %02x-%02x %02x %02x %02x (off==%08x,block=0x%08x)\n",
                 ((unsigned char *)index)[0], ((unsigned char *)index)[1], ((unsigned char *)index)[2], ((unsigned char *)index)[3], ((unsigned char *)index)[4], ((unsigned char *)index)[5], ((unsigned char *)index)[6], ((unsigned char *)index)[7], log->last_offset, log->last_block);
        return 0;
    }
    MC_DEBUG(0, 0x20000, "Can't open logfile index:%s\n", strerror(errno));
    if (log->flags & 0x2000000)
        log->flags ^= 0x2000000;
    return -1;
}

int log_index_write(logfile_t *log)
{
    unsigned int index[3];
    int offset = 0;
    int block = 0;
    unsigned int a;
    unsigned int b;

    if (log->index_fd < 0) {
        mc_print(0, "index file not open\n");
        return -1;
    }
    if (log->flags & 0x10000)
        offset = log->size - log->block_size;
    else if (log->offset != 0)
        offset = log->offset - log->block_size;
    if (log->block_no != 0)
        block = log->block_no - 1;
    a = htonl(offset);
    b = htonl(block);
    index[1] = b;
    index[0] = a;
    MC_DEBUG(0, 0x20000,
             "writing to index file :%02x %02x %02x %02x-%02x %02x %02x %02x (off==%08x,block=0x%08x,%d)\n",
             ((unsigned char *)index)[0], ((unsigned char *)index)[1], ((unsigned char *)index)[2],
             ((unsigned char *)index)[3], ((unsigned char *)index)[4], ((unsigned char *)index)[5],
             ((unsigned char *)index)[6], ((unsigned char *)index)[7], htonl(a), htonl(b), block);
    if (lseek(log->index_fd, 0, SEEK_SET) < 0) {
        MC_DEBUG(0, 0x20000, "FAILED lseek() index file %s\n", strerror(errno));
        return -1;
    }
    if (write(log->index_fd, index, 8) < 0) {
        MC_DEBUG(0, 0x20000, "FAILED writing index file %s\n", strerror(errno));
        return -1;
    }
    return 0;
}

int log_toggle_open(logfile_t *log)
{
    int toggle_no = 0;
    short term[1] = { 0 };
    int len;
    unsigned int value[2];

    if (log->toggle_fd < 0) {
        len = strlen(log->dir);
        strncpy(&log->dir[len], "logfile.toggleindex", sizeof(log->dir) - len);
        log->toggle_fd = open(log->dir, O_RDWR | O_CREAT | O_EXCL | 0x20, 0644);
        if (log->toggle_fd >= 0) {
            mc_print(0, "Logfile toggleindex created\n");
            log->toggle_no = toggle_no;
        } else {
            if (errno != EEXIST) {
                if (log->flags & 0x2000000) {
                    mc_print(0, "Can't open logfile toggleindex: %s\n", strerror(errno));
                    log->flags ^= 0x2000000;
                }
                log->dir[len] = toggle_no;
                return -1;
            }
            log->toggle_fd = open(log->dir, O_RDWR | 0x20, 0644);
            if (log->toggle_fd < 0) {
                mc_print(0, "Can't open existing logfile toggleindex: %s\n", strerror(errno));
                log->dir[len] = term[0];
                return -1;
            }
            if (read(log->toggle_fd, value, 4) != 4) {
                mc_print(0, "Reading logfile toggleindex FAILED: %s\n", strerror(errno));
                log->dir[len] = term[0];
                return -1;
            }
            log->toggle_no = ntohl(value[0]);
            MC_DEBUG(2, 0x20000, "reading toggle number :%02x %02x %02x %02x (%08d)\n",
                     ((unsigned char *)value)[0], ((unsigned char *)value)[1], ((unsigned char *)value)[2],
                     ((unsigned char *)value)[3], log->toggle_no);
        }
        log->dir[len] = '\0';
    }
    return 0;
}

int log_toggle_rename(logfile_t *log)
{
    int len = strlen(log->dir);
    int fd;
    int ret;

    while ((unsigned int)log->toggle_no <= 0xffffffe) {
        snprintf(log->dir + len, 0x800 - len, "LOGFILE.OLD%04x", log->toggle_no);
        fd = open(log->dir, O_RDWR | O_CREAT | O_EXCL | 0x20, 0644);
        if (fd >= 0) {
            close(fd);
            if (rename(log->path, log->dir) != 0) {
                log->dir[len] = '\0';
                mc_print(0, "toggling logfile FAILED: %s\n", strerror(errno));
                return -1;
            }
            log->dir[len] = '\0';
            log->toggle_no++;
            return 0;
        }
        if (errno != EEXIST) {
            if (log->flags & 0x2000000) {
                mc_print(0, "Can't open logfile toggleindex: %s\n", strerror(errno));
                log->flags ^= 0x2000000;
            }
            log->dir[len] = '\0';
            return -1;
        }
        mc_print(0, "logfile exist, incrementing ...\n");
        log->toggle_no++;
    }
    log->dir[len] = '\0';
    if ((unsigned int)log->toggle_no > 0xffffffe)
        return -1;
    return 0;
}

int log_toggle(logfile_t *log)
{
    unsigned long long blocks = log_disk_free(log->fd);

    if (log->max_size / 512 >= blocks)
        return 0;
    close(log->fd);
    log->fd = 0;
    log->offset = 0;
    log->block_no = 0;
    log->flags |= 1;
    log_index_write(log);
    close(log->index_fd);
    log->index_fd = -1;
    if (log_toggle_open(log) < 0) {
        if (log->flags & 0x2000000)
            mc_print(0, "getNextToggleNum() FAILED\n");
        return -1;
    }
    if (log_toggle_rename(log) < 0) {
        if (log->flags & 0x2000000)
            mc_print(0, "tryToggle() FAILED\n");
        return -1;
    }
    if (log_put_toggle_num(log) < 0) {
        if (log->flags & 0x2000000)
            mc_print(0, "log_put_toggle_num() FAILED\n");
        return -1;
    }
    mc_print(0, "%s, size %d\n", log->path, log->max_size);
    return open(log->path, log->max_size);
}

int log_check_wrap(logfile_t *log)
{
    unsigned int block;
    unsigned int next;
    int ret = -1;

    if (log->index_fd < 0)
        return ret;
    if (log->fd < 0)
        return ret;
    if (log->size >= log->last_offset + log->block_size) {
        block = log_get_block_no(log, log->last_offset);
        if (log->flags & 0x1000000)
            return ret;
        MC_DEBUG(0, 0x20000, "offs %08x last %08x block %08x\n", log->last_offset, log->last_block, block);
        if ((log->last_block ^ block) == 0) {
            if (log->size <= log->last_offset + log->block_size && log->size != 0)
                next = 0;
            else
                next = log->last_offset + log->block_size;
            if (log_get_block_no(log, next) <= block) {
                log->flags |= 1;
                return 0;
            }
        }
    } else {
        MC_DEBUG(0, 0x20000, "size %08x < offs %08x\n", log->size, log->last_offset + log->block_size);
    }
    if (log->flags & 1)
        log->flags ^= 1;
    return -1;
}
