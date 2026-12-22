#ifndef BUFFER_OCB_H
#define BUFFER_OCB_H

#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "file_attr.h"

typedef struct ocb_reply {
    int f0;
    int blocked;
    int rcvid;
    int f0c[4];
} ocb_reply_t;

typedef struct buffer_ocb {
    file_attr_t *attr;
    int ioflag;
    long long offset;
    int f10[3];
    int pid;
    int tid;
    int notify_flags;
    int notify_signal;
    buffer_t *f2c;
    int f30;
    struct buffer_ocb *next;
    struct buffer_ocb *prev;
    unsigned char level;
    char f3d[3];
    iofunc_notify_t notify[3];
    ocb_reply_t *reply;
    int f5c;
} buffer_ocb_t;

extern buffer_ocb_t *buffer_ocbs __asm__("d_0806067c");

int buffer_ocb_lock(void) __asm__("FUN_08053f60");
int buffer_ocb_trylock(void) __asm__("FUN_08053f80");
int buffer_ocb_unlock(void) __asm__("FUN_08053fa0");
buffer_ocb_t *buffer_ocb_calloc(resmgr_context_t *ctp, file_attr_t *attr) __asm__("FUN_0804b4c0");
void buffer_ocb_free(buffer_ocb_t *ocb) __asm__("FUN_0804b600");

#endif
