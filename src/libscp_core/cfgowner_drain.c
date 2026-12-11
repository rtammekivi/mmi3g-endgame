#include "scp.h"

typedef struct DrainItem {
    int a[3];
    struct DrainItem *next;
} DrainItem;

typedef struct DrainList {
    int a[3];
    DrainItem *head;
} DrainList;

typedef struct DrainOwner {
    int a[16];
    DrainList l;
} DrainOwner;

int sMsgData_Free(DrainOwner *o, DrainItem **pp) __asm__("FUN_0001603c");
int sCfgOwner_Drain(DrainOwner *o) __asm__("FUN_000160c4");

int sCfgOwner_Drain(DrainOwner *o)
{
    int ret = 0;
    DrainItem *x = NULL;

    if (o == NULL) {
        ret = 1;
    } else {
        while (o->l.head != NULL && ret == 0) {
            x = o->l.head;
            o->l.head = x->next;
            ret = sMsgData_Free(o, &x);
        }
    }
    return ret;
}
