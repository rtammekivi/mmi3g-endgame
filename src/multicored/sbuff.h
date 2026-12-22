#ifndef SBUFF_H
#define SBUFF_H

#include "conn.h"

typedef struct sbuff_list {
    pthread_mutex_t mutex;
    buffer_t *first;
    buffer_t *f0c;
    buffer_t *last;
    buffer_t *f14;
    int f18;
} sbuff_list_t;

int sbuff_attr_init(void) __asm__("FUN_08054b20");
buffer_t *sbuff_init(buffer_t *buffer, int size) __asm__("FUN_08054b40");
buffer_t *sbuff_push(sbuff_list_t *list, buffer_t *prev, buffer_t *buffer) __asm__("FUN_08054d40");
void sbuff_free(buffer_t *buffer) __asm__("FUN_08054e20");
buffer_t *sbuff_remove(multicons_t *mc, sbuff_list_t *list, buffer_t *buffer) __asm__("FUN_08054f40");
int sbuff_append(buffer_t *buffer, const void *data, int size) __asm__("FUN_08055040");
sbuff_list_t *sbuff_list_init(sbuff_list_t *list, int size) __asm__("FUN_08055080");
buffer_t *sbuff_list_find_by_channel(sbuff_list_t *list, int channel) __asm__("FUN_08055120");
int sbuff_list_count(sbuff_list_t *list) __asm__("FUN_080551a0");
int sbuff_list_channel_size(sbuff_list_t *list, buffer_t *buffer, int *blocks) __asm__("FUN_080551e0");
buffer_t *rdbufflist_push(conn_t *conn, buffer_t *prev, buffer_t *buffer) __asm__("FUN_08055280");

#endif
