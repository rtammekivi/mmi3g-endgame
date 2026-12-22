#ifndef CONN_H
#define CONN_H

#include <pthread.h>

typedef struct buffer {
    pthread_mutex_t mutex;
    int channel;
    int number;
    int f10;
    int size;
    int used;
    char *data;
    struct buffer *next;
    struct buffer *link;
} buffer_t;

typedef struct buffer_ring {
    int f0;
    int f4;
    int f8;
    buffer_t *first;
} buffer_ring_t;

typedef struct conn_buffers {
    int f0;
    int sync;
    pthread_mutex_t *in_mutex;
    buffer_ring_t *out;
    buffer_t *sock;
    buffer_t *file;
} conn_buffers_t;

typedef struct channel {
    int id;
    int f4;
    int count;
    int fc;
    buffer_t *buffer;
    int (*handler)(const char *data);
} channel_t;

typedef struct multicons {
    unsigned char escape;
    unsigned char command;
    char escaped;
    char pending;
    unsigned char out_escape;
    char out_command;
    char f6[6];
    int in_channel;
    int out_channel;
    pthread_mutex_t mutex;
    char f1c;
    unsigned char state;
    unsigned char level;
    char f1f[9];
    int f28;
    int f2c;
    int nbytes;
    int f34;
    int f38;
    channel_t channels[128];
} multicons_t;

typedef struct multifile {
    int state;
    int channel;
    int length;
    int offset;
} multifile_t;

typedef struct conn_socket {
    int f0;
    int fd;
    unsigned char flags;
} conn_socket_t;

typedef struct conn_desc {
    unsigned char *level;
    int f4[4];
    const char *name;
} conn_desc_t;

typedef struct conn {
    unsigned short state;
    unsigned short file_state;
    conn_desc_t *desc;
    conn_socket_t *sock;
    int fc[2];
    void *poll;
    conn_buffers_t *buffers;
    multicons_t *multicons;
    multifile_t *multifile;
    int f24[39];
    int fc0;
    int fc4[8];
    unsigned short flags;
    unsigned short events;
    int fe8;
    int last_write;
} conn_t;

int conn_write(conn_t *conn, const void *data, int size) __asm__("FUN_0804a720");

#endif
