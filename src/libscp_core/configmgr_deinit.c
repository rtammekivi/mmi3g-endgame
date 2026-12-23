#include "scp.h"

typedef struct DiSection {
    const char *name;
} DiSection;

typedef struct DiChain {
    DiSection *first;
} DiChain;

typedef struct DiNode {
    int a0;
    struct DiNode *next;
} DiNode;

typedef struct DiMgr {
    StarRec_PAL_Mutex mutex;
    DiChain *chain;
    DiNode *list;
} DiMgr;

int sConfig_RemoveSection(DiMgr *o, const char *key) __asm__("FUN_0000e6a0");
int sL3_Free(DiNode **l) __asm__("FUN_0000df2c");
int ConfigMgr_DeInit(DiMgr **pm);

int ConfigMgr_DeInit(DiMgr **pm)
{
    int ret = 0;
    DiNode *node = NULL;
    DiMgr *m;
    DiSection *sec;
    DiNode *n;

    if (pm == NULL) {
        ret = 2;
    } else if (*pm == NULL) {
        ret = 1;
    } else {
        if ((*pm)->mutex != NULL) {
            if (StarRec_PAL_MutexWait((*pm)->mutex) != 0) {
                ret = 3;
            }
        }
        while (ret == 0 && (*pm)->chain != NULL) {
            m = *pm;
            sec = m->chain->first;
            if (sec != NULL) {
                ret = sConfig_RemoveSection(m, sec->name);
            } else {
                ret = sConfig_RemoveSection(m, NULL);
            }
        }
        while (ret == 0 && (*pm)->list != NULL) {
            m = *pm;
            n = m->list;
            node = n;
            m->list = n->next;
            if (sL3_Free(&node) != 0) {
                ret = 3;
            }
        }
        if ((*pm)->mutex != NULL) {
            if (StarRec_PAL_MutexDeInit(&(*pm)->mutex) != 0) {
                ret = 3;
            }
        }
        if (ret == 0) {
            internStarRec_PAL_free(*pm);
            *pm = NULL;
        }
    }
    return ret;
}
