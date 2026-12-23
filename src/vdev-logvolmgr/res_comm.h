#ifndef RES_COMM_H
#define RES_COMM_H

#include <pthread.h>
#include <semaphore.h>

#define RES_COMM_BUFSIZE 0x2000
#define RES_COMM_LINESIZE 0x200
#define RES_COMM_CHANNELS 32
#define RES_COMM_KEYWORDS 53
#define RES_COMM_TOKENS 20

typedef struct res_comm_buf {
    unsigned char data[RES_COMM_BUFSIZE];
    int rd;
    int wr;
    int count;
    int stop;
    pthread_mutex_t mutex;
} res_comm_buf_t;

typedef struct res_comm {
    res_comm_buf_t out;
    res_comm_buf_t in;
    char line[RES_COMM_BUFSIZE + 1];
    int linepos;
    sem_t sem;
    int (*notify)(void *arg);
    void *notify_arg;
    int (*on_close)(void *arg);
    void *close_arg;
} res_comm_t;

int pthread_mutex_lock_test(pthread_mutex_t *mutex, const char *keyword) __asm__("FUN_08048460");
int res_comm_init(res_comm_t *comm) __asm__("FUN_08048520");
int res_comm_deinit(res_comm_t *comm) __asm__("FUN_080486e0");
int res_comm_buf_put(res_comm_buf_t *buf, unsigned char c) __asm__("FUN_08048940");
int res_comm_buf_putstr(res_comm_buf_t *buf, const char *s) __asm__("FUN_08048a20");
int res_comm_input_puts(res_comm_t *comm, const char *s) __asm__("FUN_08048bc0");
void res_comm_buf_stop(res_comm_buf_t *buf) __asm__("FUN_08048c60");
void res_comm_buf_resume(res_comm_buf_t *buf) __asm__("FUN_08048c80");
int res_comm_input_put(res_comm_t *comm, unsigned char c) __asm__("FUN_08048ca0");
int res_comm_buf_putline(res_comm_buf_t *buf, const char *line) __asm__("FUN_08048da0");
int res_comm_buf_get(res_comm_buf_t *buf) __asm__("FUN_08048e60");
int res_comm_output_get(res_comm_t *comm) __asm__("FUN_08048f40");
int res_comm_output_read(res_comm_t *comm, unsigned char *data, int size) __asm__("FUN_08049020");
int res_comm_output_avail(res_comm_t *comm) __asm__("FUN_08049160");
int res_comm_set_callback(res_comm_t *comm, int (*on_close)(void *arg), void *arg) __asm__("FUN_08049220");
int res_comm_set_notify(res_comm_t *comm, int (*notify)(void *arg), void *arg) __asm__("FUN_08049240");
int res_comm_send_line(res_comm_t *comm, const char *line) __asm__("FUN_08049260");
const char *res_comm_strerror(int code) __asm__("FUN_080495a0");
int res_comm_keyword(const char *word) __asm__("FUN_08049a00");
int res_comm_send_result(res_comm_t *comm, int code) __asm__("FUN_08049a80");
int res_comm_analyze_line(res_comm_t *comm, const char *line) __asm__("FUN_0804a420");
int res_comm_check_input(res_comm_t *comm) __asm__("FUN_0804cf60");

#endif
