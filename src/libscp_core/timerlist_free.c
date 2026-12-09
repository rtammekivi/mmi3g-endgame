#include "scp.h"

typedef struct TimerEntry {
    int a0;
    int id;
    void *data;
    struct TimerEntry *next;
} TimerEntry;

typedef struct TimerList {
    int a[3];
    TimerEntry *head;
    void *timer;
} TimerList;

int StarRec_PAL_TimerStop(void *timer, int id);
int sTimerList_Free(TimerList *l) __asm__("FUN_0002bd0c");

int sTimerList_Free(TimerList *l)
{
    int ret = 0;
    TimerEntry *e;

    if (l == NULL) {
        ret = 1;
    } else {
        e = l->head;
        while (e != NULL && ret == 0) {
            if (StarRec_PAL_TimerStop(l->timer, e->id) != 0) {
                ret = 4;
            } else {
                e = e->next;
            }
        }
        while (l->head != NULL) {
            e = l->head;
            l->head = e->next;
            internStarRec_PAL_free(e->data);
            e->data = NULL;
            internStarRec_PAL_free(e);
        }
    }
    return ret;
}
