#ifndef LVM_H
#define LVM_H

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>

typedef enum lvm_loglevel {
    LVM_LOG_ALL,
    LVM_LOG_TRACE,
    LVM_LOG_DEBUG,
    LVM_LOG_INFO,
    LVM_LOG_NOTICE,
    LVM_LOG_ERROR,
    LVM_LOG_NONE
} lvm_loglevel_t;

extern lvm_loglevel_t lvm_loglevel __asm__("d_0806e4c8");
void lvm_log_enter(const char *func, int line) __asm__("FUN_08063620");

#define LVM_TRACE(level, line, ...) \
    do { \
        if (lvm_loglevel <= (level)) { \
            lvm_log_enter(__FUNCTION__, line); \
            printf(__VA_ARGS__); \
            fflush(stdout); \
        } \
    } while (0)

#define LVM_BADPTR(p) (((p) == NULL) || ((p) == (void *)-1))

typedef struct io_obj io_obj_t;

struct io_obj {
    io_obj_t *(*open)(io_obj_t *obj, int oflag);
    int (*read)(io_obj_t *obj, void *buf, int nbytes);
    int (*write)(io_obj_t *obj, void *buf, int nbytes);
    int (*stat)(io_obj_t *obj, struct stat *st);
    int (*seek)(io_obj_t *obj, int op, long long *pos);
    int (*f14)(io_obj_t *obj);
    int (*close)(io_obj_t *obj);
};

typedef struct io_dirent {
    io_obj_t *obj;
    char name[0x100];
} io_dirent_t;

typedef struct io_dir {
    io_obj_t io;
    struct stat st;
    io_dirent_t *entries[0x100];
} io_dir_t;

typedef struct io_dir_ocb {
    io_obj_t io;
    io_dir_t *dir;
    int pos;
} io_dir_ocb_t;

#endif
