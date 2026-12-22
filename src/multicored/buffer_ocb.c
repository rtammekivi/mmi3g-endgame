#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "mc_log.h"

typedef struct ocb_reply {
    int f0[7];
} ocb_reply_t;

typedef struct buffer_ocb {
    int f0[2];
    long long offset;
    int f10[3];
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    struct buffer_ocb *next;
    struct buffer_ocb *prev;
    unsigned char f3c;
    char f3d[27];
    ocb_reply_t *reply;
    int f5c;
} buffer_ocb_t;

typedef struct buffer_ctp {
    int f0[3];
    int fc;
    int f10;
} buffer_ctp_t;

typedef struct buffer_attr {
    int f0[26];
    int f68;
    int f6c;
} buffer_attr_t;

extern pthread_mutex_t buffer_ocb_mutex __asm__("d_08060680");
extern buffer_ocb_t *buffer_ocbs __asm__("d_0806067c");

int buffer_ocb_lock(void) __asm__("FUN_08053f60");
int buffer_ocb_trylock(void) __asm__("FUN_08053f80");
int buffer_ocb_unlock(void) __asm__("FUN_08053fa0");
buffer_ocb_t *buffer_ocb_calloc(buffer_ctp_t *ctp, buffer_attr_t *attr) __asm__("FUN_0804b4c0");
void buffer_ocb_free(buffer_ocb_t *ocb) __asm__("FUN_0804b600");

buffer_ocb_t *buffer_ocb_calloc(buffer_ctp_t *ctp, buffer_attr_t *attr)
{
    buffer_ocb_t *ocb;

    MC_DEBUG(2, 0x10000, "buffer_ocb_calloc for 0x%08x\n", ((int *)attr)[12]);
    ocb = calloc(1, sizeof(*ocb));
    if (ocb == NULL) {
        mc_print(0, "buffer_ocb_calloc: couldn't allocate %d bytes\n", sizeof(*ocb));
        return NULL;
    }
    ocb->offset = 0;
    ocb->f30 = attr->f6c;
    ocb->f2c = attr->f68;
    ocb->f3c = 0xff;
    ocb->f1c = ctp->fc;
    ocb->f20 = ctp->f10;
    ocb->f24 = 0;
    ocb->f28 = 0;
    ocb->reply = malloc(sizeof(ocb_reply_t));
    if (ocb->reply == NULL) {
        free(ocb);
        mc_print(0, "buffer_ocb_calloc: couldn't allocate %d bytes for reply\n", sizeof(*ocb));
        return NULL;
    }
    memset(ocb->reply, 0, sizeof(ocb_reply_t));
    buffer_ocb_lock();
    ocb->next = buffer_ocbs;
    ocb->prev = NULL;
    if (ocb->next != NULL)
        ocb->next->prev = ocb;
    buffer_ocbs = ocb;
    buffer_ocb_unlock();
    return ocb;
}

void buffer_ocb_free(buffer_ocb_t *ocb)
{
    buffer_ocb_lock();
    if (ocb->prev != NULL)
        ocb->prev->next = ocb->next;
    else
        buffer_ocbs = ocb->next;
    if (ocb->next != NULL)
        ocb->next->prev = ocb->prev;
    buffer_ocb_unlock();
    MC_DEBUG(3, 0x10000, "\nbuffer_ocb_free\n");
    if (ocb->reply != NULL)
        free(ocb->reply);
    free(ocb);
}

int buffer_ocb_lock(void)
{
    return pthread_mutex_lock(&buffer_ocb_mutex);
}

int buffer_ocb_trylock(void)
{
    return pthread_mutex_trylock(&buffer_ocb_mutex);
}

int buffer_ocb_unlock(void)
{
    return pthread_mutex_unlock(&buffer_ocb_mutex);
}
