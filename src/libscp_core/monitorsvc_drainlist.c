#include "scp.h"

typedef struct LogElem {
    int a0;
    int a4;
    char *text;
    char *name;
} LogElem;

typedef struct LogOwner {
    int a0[36];
    void *list;
    StarRec_PAL_Mutex mutex;
    int count;
} LogOwner;

int StarRec_LL_isEmpty(void *list, int *empty);
int StarRec_LL_getFirst(void *list, LogElem **e);
int StarRec_LL_remove(void *list, LogElem *e);
int sMonitorSvc_DrainList(LogOwner *o) __asm__("FUN_00019a40");

int sMonitorSvc_DrainList(LogOwner *o)
{
    int ret = 1;
    int empty;
    LogElem *e = NULL;
    int rc;
    int next;

    empty = 0;

    if (o == NULL || o->mutex == NULL || o->list == NULL || StarRec_PAL_MutexWait(o->mutex) != 0) {
        ret = 0;
        goto done;
    }
    if (StarRec_LL_isEmpty(o->list, &empty) != 0) {
        ret = 0;
    } else {
        if (empty == 0) {
            if (StarRec_LL_getFirst(o->list, &e) != 0) {
                ret = 0;
            } else {
                while (e != NULL) {
                    rc = StarRec_LL_remove(o->list, e);
                    if (rc != 0) {
                        ret = 0;
                        e = NULL;
                    } else {
                        if (e->name != NULL) {
                            internStarRec_PAL_free(e->name);
                            e->name = NULL;
                        }
                        if (e->text != NULL) {
                            internStarRec_PAL_free(e->text);
                            e->text = NULL;
                        }
                        internStarRec_PAL_free(e);
                        e = NULL;
                        next = StarRec_LL_getFirst(o->list, &e);
                        if (next != 0 && next != 3) {
                            ret = 0;
                            e = NULL;
                        }
                    }
                }
            }
        }
        if (ret != 0) {
            o->count = 0;
        }
    }
    if (StarRec_PAL_MutexSignal(o->mutex) != 0) {
        ret = 0;
    }
done:
    return ret;
}
