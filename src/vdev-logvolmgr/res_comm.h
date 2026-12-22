#ifndef RES_COMM_H
#define RES_COMM_H

#include <pthread.h>
#include <semaphore.h>

#define RES_COMM_BUFSIZE 0x2000

typedef struct res_comm_buf {
    char data[RES_COMM_BUFSIZE];
    int rd;
    int wr;
    int count;
    int closed;
    pthread_mutex_t mutex;
} res_comm_buf_t;

typedef struct res_comm {
    res_comm_buf_t out;
    res_comm_buf_t in;
    char line[RES_COMM_BUFSIZE];
    int unused[2];
    sem_t sem;
    unsigned int linepos;
    int reserved;
    int (*on_close)(void *arg);
    void *close_arg;
} res_comm_t;

int res_comm_init(res_comm_t *comm) __asm__("FUN_08048520");
int res_comm_deinit(res_comm_t *comm) __asm__("FUN_080486e0");
int res_comm_buf_put(res_comm_buf_t *buf, char c) __asm__("FUN_08048940");
int res_comm_buf_putstr(res_comm_buf_t *buf, const char *s) __asm__("FUN_08048a20");
int res_comm_set_callback(res_comm_t *comm, int (*on_close)(void *arg), void *arg) __asm__("FUN_08049220");
int res_comm_putline(res_comm_t *comm, const char *line) __asm__("FUN_08049260");

#endif
