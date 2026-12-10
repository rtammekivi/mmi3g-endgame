#include "scp.h"

typedef struct HrNode {
    const char *name;
    unsigned int hash;
    int a8;
    struct HrNode *next;
} HrNode;

typedef struct HrList {
    void *mem;
    HrNode *head;
} HrList;

unsigned int sHash_Text(const char *text) __asm__("FUN_0000be80");
int sHashList_Remove(HrList *l, const char *name) __asm__("FUN_0000c490");

int sHashList_Remove(HrList *l, const char *name)
{
    int ret = 3;
    HrNode *cur = NULL;
    HrNode *prev;
    unsigned int hash;

    if (l == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else if (*name == 0) {
        ret = 2;
    } else {
        hash = sHash_Text(name);
        cur = l->head;
        prev = cur;
        while (cur != NULL && ret != 0) {
            if (hash == cur->hash) {
                if (StarRec_PAL_strcmp(cur->name, name) == 0) {
                    if (prev == cur) {
                        l->head = prev->next;
                    } else {
                        prev->next = cur->next;
                    }
                    ret = 0;
                    MemMgr_Free__(l->mem, cur);
                    MemMgr_Free__(l->mem, &cur);
                }
            }
            if (ret != 0) {
                prev = cur;
                cur = prev->next;
            }
        }
    }
    return ret;
}
