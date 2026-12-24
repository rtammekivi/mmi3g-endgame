#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include "logfile.h"
#include "mc_log.h"

extern unsigned int mc_features_enabled __asm__("d_080602c8");
extern int mc_exiting __asm__("d_08060364");
extern char log_marks[] __asm__("d_0805fb08");

int log_block_reset(log_block_t *block)
{
    memset(block->data, 0, block->data_size);
    block->used = 0;
    return 0;
}

unsigned int log_block_number(log_block_t *block, unsigned int number)
{
    snprintf(block->data + block->data_size, block->reserved + 1, "%c4%06d", 0xe6, number);
    return number;
}

log_block_t *log_block_create(int size)
{
    log_block_t *block = NULL;

    if (size != 0) {
        block = malloc(sizeof(*block));
        if (block != NULL) {
            block->data = malloc(size + 1);
            if (block->data == NULL) {
                free(block);
                return NULL;
            }
            block->size = size;
            block->reserved = 8;
            block->data_size = size - 8;
            block->used = 0;
            log_block_reset(block);
            log_block_number(block, 0);
        }
    }
    return block;
}

char *log_set_path(logfile_t *log, const char *path)
{
    char *p;

    if (log == NULL)
        return NULL;
    if (path != NULL)
        strcpy(log->path, path);
    else
        strcpy(log->path, "/var/log/LOGFILE.DAT");
    p = log->dir;
    strncpy(p, log->path, sizeof(log->dir));
    while (*++p != '\0')
        ;
    while (p != log->dir) {
        if (*p == '/') {
            p++;
            break;
        }
        p--;
    }
    *p = '\0';
    return log->dir;
}

logfile_t *log_init(logfile_t *log, int conns)
{
    if (log == NULL) {
        log = malloc(sizeof(*log));
        if (log == NULL) {
            mc_print(0, "out of memory at log_init()\n");
            return NULL;
        }
    }
    log->fd = -1;
    log->index_fd = -1;
    log->stamp[0] = 0xe6;
    log->stamp[1] = '1';
    log->stamp[2] = 'T';
    log->stamp[3] = 'S';
    log->f21c = 0xe6;
    log->f21d = '1';
    memset(log->sync, 0, conns);
    log->flags = 0x2000000;
    log->f21e = '1';
    log->block_size = 0x200;
    log->block = log_block_create(log->block_size);
    return log;
}

int log_close(logfile_t *log)
{
    if (log->index_fd != -1) {
        close(log->index_fd);
        log->index_fd = -1;
    }
    if (log->fd != -1) {
        close(log->fd);
        log->fd = -1;
        mc_print(0, "Logfile closed\n");
    }
    return 0;
}

int log_put_timestamp(logfile_t *log)
{
    if (log->block->size - (log->block->used + log->block->reserved) < 12) {
        log->flags |= 0x100;
        return 0;
    }
    snprintf(log->stamp, 11, "%c1TS%05d\n", 0xe6, (unsigned short)log->stamp_no);
    MC_DEBUG(1, 0x20000, "TS%05d, used % 4d\n", (unsigned short)log->stamp_no, log->block->used);
    log->stamp_no++;
    if (log->stamp_no == 0xffff)
        log->stamp_no = 0;
    memcpy(log->block->data + log->block->used, log->stamp, 10);
    log->f21e = '1';
    return 10;
}

void log_start(logfile_t *log)
{
    log_block_reset(log->block);
    memcpy(log->block->data + log->block->used, "\xe6" "1switch on\n" "IDX0000\n", 20);
    log->block->used += 20;
    if (mc_features_enabled & 0x80) {
        log->stamp_no = 0;
        log_put_timestamp(log);
        log->stamp_time = mc_time_ms();
    }
    mc_print(0, "logging to file starts\n");
}

int log_put_toggle_num(logfile_t *log)
{
    unsigned int value;

    if (log->toggle_fd < 0) {
        mc_print(0, "toggleindex file not open\n");
        return -1;
    }
    value = htonl(log->toggle_no);
    MC_DEBUG(2, 0x20000, "writing toggle number :%02x %02x %02x %02x (%08d)\n", ((unsigned char *)&value)[0],
             ((unsigned char *)&value)[1], ((unsigned char *)&value)[2], ((unsigned char *)&value)[3], log->toggle_no);
    lseek(log->toggle_fd, 0, SEEK_SET);
    return write(log->toggle_fd, &value, 4) < 0 ? -1 : 0;
}

int log_find_escape(const char *data, int size)
{
    int i;

    for (i = 0; i < size; i++)
        if (data[i] == (char)0xe6)
            return i;
    return -1;
}

unsigned int log_get_block_no(logfile_t *log, int offset)
{
    char text[10];
    unsigned int block = 0;

    if (lseek(log->fd, offset + log->block_size - 6, SEEK_SET) < 0) {
        mc_print(0, "log_get_block_no, doing lseek: %s\n", strerror(errno));
        log->flags |= 0x1000000;
        return 0;
    }
    if (read(log->fd, text, 6) < 0) {
        mc_print(0, "log_get_block_no, doing read: %s\n", strerror(errno));
        log->flags |= 0x1000000;
        return 0;
    }
    text[6] = '\0';
    block = atoi(text);
    MC_DEBUG(2, 0x20000, "offset %08x block %08x\n", offset, block);
    return block;
}

int log_write_block(logfile_t *log)
{
    unsigned int done = 0;
    unsigned int size;
    int ret;

    MC_DEBUG(2, 0x20000, "log_write_block\n");
    if (log->fd <= 0)
        return -1;
    if (log->flags & 0x10000)
        log->flags ^= 0x10000;
    if (log_block_number(log->block, log->block_no) > 0xf423e)
        log->flags |= 0x4000000;
    if (log->offset >= log->max_size - 1) {
        MC_DEBUG(0, 0x20000, "<----- %08x\n", log->offset);
        log->offset = 0;
        if (lseek(log->fd, 0, SEEK_SET) < 0) {
            mc_print(0, "lseek to begin of file: %s\n", strerror(errno));
            return -1;
        }
    }
    if (mc_exiting == 0)
        MC_DEBUG(1, 0x20000, "write  %08x block %08x\n", log->offset, log->block_no);
    else
        MC_DEBUG(0, 0x20000, "write  %08x block %08x\n", log->offset, log->block_no);
    log->block_no++;
    if (log->block_size > (size = log->block->size))
        size = log->block_size;
    while (done < size) {
        ret = write(log->fd, log->block->data + done, size - done);
        if (ret >= 0) {
            done += ret;
        } else if (errno != EINTR) {
            mc_print(0, "writeBlock: %s\n", strerror(errno));
            return ret;
        }
    }
    log->offset += done;
    if (log->offset >= log->max_size - 1) {
        MC_DEBUG(2, 0x20000, "<----- %08x\n", log->offset);
        log->offset = 0;
        if (lseek(log->fd, 0, SEEK_SET) < 0) {
            mc_print(0, "lseek to begin of file:%s\n", strerror(errno));
            return -1;
        }
    }
    log_block_reset(log->block);
    return log->block_size;
}

int log_write(logfile_t *log, int id, const char *data, int size)
{
    int done = 0;
    unsigned int pos = log->block->used;
    const char *p;
    int left;
    int escape;
    int n;
    unsigned int failed = 0x1000000;

    if ((mc_features_enabled & 0x80) && (log->flags & 0x100)) {
        if (log_put_timestamp(log) > 0) {
            pos += 10;
            log->flags ^= 0x100;
            log->block->used += 10;
        }
    }
    if (log->f21e != log_marks[id]) {
        if (pos < (unsigned int)log->block->data_size) {
            log->block->data[pos++] = 0xe6;
            log->block->used++;
        }
        for (;;) {
            if (pos < (unsigned int)log->block->data_size) {
                MC_DEBUG(1, 0x20000, "conn %d:E6 %c, pos % 4d, used % 4d\n", id, log_marks[id], pos - 1,
                         log->block->used);
                break;
            }
            if (log_write_block(log) < 0) {
                log->flags |= failed;
                mc_print(0, "FAILED\n");
                return -1;
            }
            pos = 0;
        }
        log->block->data[pos] = log_marks[id];
        pos++;
        log->block->used++;
        log->f21e = log_marks[id];
    }
    while (done < size) {
        p = data + done;
        left = size - done;
        escape = log_find_escape(p, left);
        n = escape < 0 ? left : escape + 1;
        n = n > (int)(log->block->data_size - pos) ? log->block->data_size - pos : n;
        memcpy(log->block->data + pos, p, n);
        pos += n;
        log->block->used += n;
        done += n;
        if (pos < (unsigned int)log->block->data_size) {
            if (escape < 0)
                continue;
            log->block->data[pos++] = 0xe6;
            log->block->used++;
        }
        if (pos >= (unsigned int)log->block->data_size) {
            if (log_write_block(log) < 0) {
                log->flags |= failed;
                return -1;
            }
            pos = 0;
        }
    }
    return done;
}
