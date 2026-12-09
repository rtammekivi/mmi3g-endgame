#include "scp.h"

typedef struct NotifyNode {
    int a[3];
    struct NotifyNode *next;
} NotifyNode;

typedef struct NotifyData {
    int a[9];
    NotifyNode *head;
    NotifyNode *cur;
} NotifyData;

typedef struct NotifyOwner {
    int a[6];
    NotifyData *data;
} NotifyOwner;

int sNotify_One(NotifyOwner *o, NotifyNode *n, int arg) __asm__("FUN_00009310");
int sNotify_All(NotifyOwner *o, NotifyNode *skip, int arg) __asm__("FUN_00009504");

int sNotify_All(NotifyOwner *o, NotifyNode *skip, int arg)
{
    int ret = 0;
    NotifyData *d;
    NotifyNode *n;
    NotifyNode **sp = &skip;

    if (o == NULL) {
        ret = 2;
    } else if (skip == NULL) {
        ret = 2;
    } else if (arg == 0) {
        ret = 2;
    } else if ((d = o->data) == NULL) {
        ret = 2;
    } else {
        for (n = d->head; n != NULL; n = n->next) {
            if (n != skip && n != d->cur) {
                sNotify_One(o, n, arg);
            }
        }
    }
    return ret;
}
