#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "buffer_ocb.h"
#include "mc_log.h"

extern pthread_mutex_t buffer_ocb_mutex __asm__("d_08060680");

buffer_ocb_t *buffer_ocb_calloc(resmgr_context_t *ctp, file_attr_t *attr)
{
    buffer_ocb_t *ocb;

    MC_DEBUG(2, 0x10000, "buffer_ocb_calloc for 0x%08x\n", (int)attr->attr.inode);
    ocb = calloc(1, sizeof(*ocb));
    if (ocb == NULL) {
        mc_print(0, "buffer_ocb_calloc: couldn't allocate %d bytes\n", sizeof(*ocb));
        return NULL;
    }
    ocb->offset = 0;
    ocb->f30 = attr->f6c;
    ocb->f2c = attr->buffer;
    ocb->level = 0xff;
    ocb->pid = ctp->info.pid;
    ocb->tid = ctp->info.tid;
    ocb->notify_flags = 0;
    ocb->notify_signal = 0;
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
