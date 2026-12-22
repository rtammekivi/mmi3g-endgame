#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "conn.h"
#include "mc_log.h"
#include "sbuff.h"

conn_buffers_t *conn_buffers_init(int size, int count) __asm__("FUN_0804a3e0");
int conn_buffers_advance(conn_buffers_t *buffers) __asm__("FUN_0804a580");

extern unsigned short mc_config_flags __asm__("d_08060294");

conn_buffers_t *conn_buffers_init(int size, int count)
{
    conn_buffers_t *b = NULL;
    unsigned int i = 1;

    MC_DEBUG(2, 1, "connection_buffers_init(%d, %d)\n", size, count);
    if (size > 0 && count > 0) {
        b = malloc(sizeof(*b));
        if (b != NULL) {
            memset(b, 0, sizeof(*b));
            b->out = (buffer_ring_t *)sbuff_list_init(NULL, size);
            if (((sbuff_list_t *)b->out) != NULL) {
                ((sbuff_list_t *)b->out)->first->channel = 0;
                for (; i <= count; i++) {
                    if (sbuff_push(((sbuff_list_t *)b->out), NULL, sbuff_init(NULL, size)) == NULL) {
                        MC_DEBUG(1, 0x2000, "connection_buffers_init: ONLY %d buffers could be made!\n", i + 1);
                        b->f0 = i;
                        break;
                    }
                    ((sbuff_list_t *)b->out)->last->channel = i;
                    ((sbuff_list_t *)b->out)->last->number = i;
                }
                ((sbuff_list_t *)b->out)->f18 = i + 1;
                ((sbuff_list_t *)b->out)->last->next = ((sbuff_list_t *)b->out)->first;
                b->file = ((sbuff_list_t *)b->out)->first;
                b->sock = ((sbuff_list_t *)b->out)->first;
            }
            b->in_mutex = (pthread_mutex_t *)sbuff_list_init(NULL, 0x5b4);
            if (b->in_mutex == NULL)
                mc_print(0, "connection_buffers_init: unable to initialize inbuffer list!\n");
        }
    }
    return b;
}

int conn_buffers_advance(conn_buffers_t *buffers)
{
    int ret = 0;

    if (buffers != NULL) {
        ret = pthread_mutex_lock((pthread_mutex_t *)buffers->out);
        if (ret == 0) {
            if (buffers->sock == NULL) {
                buffers->sock = buffers->out->first;
                if (buffers->sock == NULL) {
                    mc_print(0, "no output buffer for me, exit\n");
                    pthread_mutex_unlock((pthread_mutex_t *)buffers->out);
                    exit(-1);
                }
                if (buffers->sock->next->used != 0)
                    buffers->sock = buffers->sock->next;
            }
            if (mc_config_flags & 0x20)
                mc_config_flags ^= 0x20;
            if (buffers->sock->next->used == 0) {
                do {
                    buffers->sock = buffers->sock->next;
                    if (!(mc_config_flags & 2))
                        buffers->file = buffers->sock;
                    if (buffers->sock == buffers->out->first)
                        break;
                } while (buffers->sock->used == 0);
            }
            ret = pthread_mutex_unlock((pthread_mutex_t *)buffers->out);
        }
    }
    return ret;
}
