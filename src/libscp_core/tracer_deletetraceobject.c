#include "scp.h"

typedef struct DtNode {
    char *name;
    int a[6];
    struct DtNode *next;
} DtNode;

typedef struct DtTracer {
    void *cfg;
    int a[2];
    DtNode *head;
    DtNode *tail;
} DtTracer;

int ConfigMgr_DeleteKey(void *c, const char *key, void *x);
int sHolder_Free(DtNode **h) __asm__("FUN_000230f0");

int Tracer_DeleteTraceObject(DtTracer *t, const char *name)
{
    int ret = 0;
    DtNode *cur = NULL;
    DtNode *prev = NULL;
    int found = 0;

    if (t == NULL || name == NULL) {
        ret = 3;
    } else {
        cur = t->head;
        while (ret == 0 && cur != NULL) {
            if (StarRec_PAL_strcmp(name, cur->name) == 0) {
                found = 1;
                if (prev == NULL) {
                    t->head = t->head->next;
                    if (ConfigMgr_DeleteKey(t->cfg, name, NULL) != 0) {
                        ret = 1;
                    }
                    sHolder_Free(&cur);
                } else if (cur == t->tail) {
                    t->tail = prev;
                    prev->next = NULL;
                    if (ConfigMgr_DeleteKey(t->cfg, name, NULL) != 0) {
                        ret = 1;
                    }
                    sHolder_Free(&cur);
                } else {
                    prev->next = cur->next;
                    if (ConfigMgr_DeleteKey(t->cfg, name, NULL) != 0) {
                        ret = 1;
                    }
                    sHolder_Free(&cur);
                }
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        if (found == 0) {
            ret = 2;
        }
    }
    return ret;
}
