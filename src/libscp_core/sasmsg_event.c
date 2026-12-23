#include "scp.h"

typedef struct PoolItem {
    int kind;
    char *data;
    struct PoolItem *next;
} PoolItem;

typedef struct PoolIf {
    int a[5];
    int (*sendInfo)(struct PoolIf *rif, char *text, int len, int *sent);
} PoolIf;

typedef struct Pool {
    int a[5];
    StarRec_PAL_Sema sema;
    int a24[3];
    PoolIf *rif;
} Pool;

int sPool_Push(Pool *pool, PoolItem *item) __asm__("FUN_000384e4");
void sSasMsg_Event(Pool *pool, const char *name, const char *desc, const char *reason) __asm__("FUN_00038764");

void sSasMsg_Event(Pool *pool, const char *name, const char *desc, const char *reason)
{
    char *buf = NULL;
    int sent = 0;
    int len;
    PoolItem *item;

    if (desc == NULL || reason == NULL) {
        return;
    }
    if (name == NULL || pool == NULL) {
        return;
    }
    len = StarRec_PAL_strlen("EVNT SAC NAME= DESCRIPTION='' REASON='';");
    len += StarRec_PAL_strlen(desc);
    len += StarRec_PAL_strlen(reason);
    len += StarRec_PAL_strlen(name);
    len++;
    buf = internStarRec_PAL_calloc(1, len);
    if (buf == NULL) {
        return;
    }
    StarRec_PAL_strcpy(buf, "EVNT SAC NAME=");
    StarRec_PAL_strcat(buf, name);
    StarRec_PAL_strcat(buf, " DESCRIPTION='");
    StarRec_PAL_strcat(buf, desc);
    StarRec_PAL_strcat(buf, "' REASON='");
    StarRec_PAL_strcat(buf, reason);
    StarRec_PAL_strcat(buf, "';");
    item = internStarRec_PAL_calloc(1, 12);
    if (item != NULL) {
        item->kind = 1;
        item->next = NULL;
        item->data = buf;
        sPool_Push(pool, item);
        __asm__ ("");
        StarRec_PAL_SemaSignal(pool->sema);
    } else {
        pool->rif->sendInfo(pool->rif, buf, len, &sent);
        internStarRec_PAL_free(buf);
    }
}
