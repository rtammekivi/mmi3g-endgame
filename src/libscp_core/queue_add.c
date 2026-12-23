#include "scp.h"

typedef struct NqNode {
    struct NqNode *next;
    char *key;
    unsigned int hash;
    void *value;
} NqNode;

typedef struct NamedQueue {
    StarRec_PAL_Mutex mutex;
    int count;
    int a8;
    NqNode *tail;
    NqNode *free;
} NamedQueue;

int sQueue_RemoveByName(NamedQueue *m, const char *key, NqNode **out) __asm__("FUN_000175b4");
int sQueue_Pop(NamedQueue *m, NqNode **out) __asm__("FUN_00017534");
unsigned int sHash_Mask(const char *key) __asm__("FUN_000174d4");
int sQueue_Add(NamedQueue *m, const char *key, void *value, NqNode **out) __asm__("FUN_0001778c");

static __inline__ int sQueue_Insert(NamedQueue *m, const char *key, void *value, NqNode **out)
{
    int ret = 0;
    NqNode *node;

    if (*out != NULL) {
        ret = 1;
    } else {
        if (m->free == NULL) {
            ret = sQueue_RemoveByName(m, key, out);
            if (ret == 0 && *out == NULL) {
                ret = sQueue_Pop(m, out);
            }
        }
        if (ret == 0) {
            node = m->free;
            node->key = internStarRec_PAL_calloc(StarRec_PAL_strlen(key) + 1, 1);
            if (node->key == NULL) {
                ret = 2;
            }
            StarRec_PAL_strcpy(node->key, key);
            node->hash = sHash_Mask(key);
            node->value = value;
            m->free = m->free->next;
            node->next = NULL;
            if (m->tail != NULL) {
                node->next = m->tail->next;
                m->tail->next = node;
            } else {
                node->next = node;
            }
            m->tail = node;
            m->count++;
        }
    }
    return ret;
}

int sQueue_Add(NamedQueue *m, const char *key, void *value, NqNode **out)
{
    int ret;

    if (m == NULL || key == NULL || value == NULL || out == NULL || *out != NULL) {
        ret = 1;
    } else {
        ret = 3;
        if (StarRec_PAL_MutexWait(m->mutex) == 0) {
            ret = sQueue_Insert(m, key, value, out);
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
