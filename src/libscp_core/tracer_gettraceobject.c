#include "scp.h"

typedef struct TraceObj {
    char *name;
    int a;
    int b;
    int c;
    int a16[3];
    struct TraceObj *next;
} TraceObj;

typedef struct TraceOwner {
    int a[3];
    TraceObj *head;
} TraceOwner;

int Tracer_GetTraceObject(TraceOwner *t, const char *name, int *a, int *c, int *b)
{
    int ret = 0;
    int found = 0;
    TraceObj *n;

    if (t == NULL || name == NULL) {
        ret = 3;
    } else if (a == NULL || c == NULL || b == NULL) {
        ret = 3;
    } else {
        n = t->head;
        while (ret == 0 && n != NULL && found != 1) {
            if (StarRec_PAL_strcmp(name, n->name) == 0) {
                found = 1;
            } else {
                n = n->next;
            }
        }
        if (found == 1) {
            if (n != NULL) {
                *a = n->a;
                *b = n->b;
                *c = n->c;
            } else {
                ret = 1;
            }
        } else {
            *a = 0;
            ret = 2;
            *b = 0;
            *c = 0;
        }
    }
    return ret;
}
