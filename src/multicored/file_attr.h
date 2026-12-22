#ifndef FILE_ATTR_H
#define FILE_ATTR_H

#include <sys/iofunc.h>
#include "conn.h"

typedef struct file_attr {
    iofunc_attr_t attr;
    int f58;
    char f5c;
    char f5d[3];
    unsigned int f60;
    char *name;
    buffer_t *buffer;
    int f6c;
    conn_t *conn;
    struct file_attr *next;
    struct file_attr *children;
    int f7c;
} file_attr_t;

typedef struct file_conn {
    int f0[42];
    file_attr_t *root;
    file_attr_t *cwd;
    pthread_mutex_t mutex;
} file_conn_t;

file_attr_t *io_attr_calloc(void) __asm__("FUN_08053fc0");
int io_attr_init(file_attr_t *attr, const char *name, int mode) __asm__("FUN_08054060");
void resmgr_lists_init(file_conn_t *conn) __asm__("FUN_08054140");
void io_attr_free(file_attr_t *attr) __asm__("FUN_080541c0");
int attr_list_lock(file_conn_t *conn) __asm__("FUN_08054260");
int attr_list_unlock(file_conn_t *conn) __asm__("FUN_08054280");
int list_add_sub(file_conn_t *conn, file_attr_t *dir, file_attr_t *attr) __asm__("FUN_080542a0");
file_attr_t *attr_list_find(file_conn_t *conn, const char *name, unsigned int *mode, int *err) __asm__("FUN_08054400");
int attr_list_remove(file_conn_t *conn, file_attr_t *attr) __asm__("FUN_08054600");
int attr_list_count(file_attr_t *dir) __asm__("FUN_08054740");
int attr_list_fsize(file_attr_t *attr, int *blocks) __asm__("FUN_08054780");
int attr_list_read(file_attr_t *dir, char *buf, int *size, int count, long long *offset) __asm__("FUN_08054820");

#endif
