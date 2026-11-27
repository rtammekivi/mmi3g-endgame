#ifndef MMF_MRA_H
#define MMF_MRA_H

#include <stdlib.h>
#include <errno.h>
#include <pthread.h>

struct mmf_mra_pool;

struct mmf_buffer {
    int pad0;
    char *start;
    unsigned size;
};

struct mmf_buffer_iface {
    void *pad[4];
    void (*addref)(struct mmf_buffer *buf);
    void (*release)(struct mmf_buffer *buf);
};

struct mmf_mra_elem {
    char *ptr;
    unsigned info;
};

struct mmf_mra {
    int nelems;
    unsigned used;
    struct mmf_mra_pool *pool;
    struct mmf_buffer *bufs[4];
    struct mmf_mra_elem *elems;
    struct mmf_mra *next;
    struct mmf_mra *prev;
};

struct mmf_mra_pool {
    int count;
    int nelems;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    struct mmf_mra_elem *elems;
    struct mmf_mra *mras;
    struct mmf_mra *free;
    struct mmf_mra *used;
};

#define MRA_ELEM_TYPE(info) ((int)(info) < 0 ? ((info) >> 24) & 0x7f : (info) != 0)

#endif
