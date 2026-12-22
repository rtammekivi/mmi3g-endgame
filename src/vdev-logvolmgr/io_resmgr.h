#ifndef IO_RESMGR_H
#define IO_RESMGR_H

#include <errno.h>
#include <unistd.h>

struct lvm_attr;
#define IOFUNC_ATTR_T struct lvm_attr
#define THREAD_POOL_PARAM_T dispatch_context_t
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include "lvm.h"

typedef struct lvm_attr {
    iofunc_attr_t attr;
    io_obj_t *obj;
    char path[0x100];
    iofunc_notify_t notify[3];
    int f174;
} lvm_attr_t;

int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra) __asm__("FUN_080443c0");
int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08044580");
int io_writed(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08044d20");
int io_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb) __asm__("FUN_08042ee0");
int io_stat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08044b80");
int io_lseek(resmgr_context_t *ctp, io_lseek_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08044220");
int io_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08044300");

int io_resmgr_cleanup(void) __asm__("FUN_08044760");
int io_resmgr_start(const char *path) __asm__("FUN_08044800");

#endif
