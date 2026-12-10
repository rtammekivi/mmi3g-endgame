#include "scp.h"

typedef struct HbNode {
    const char *name;
    unsigned int hash;
    int a8;
    struct HbNode *next;
} HbNode;

typedef struct HbList {
    void *mem;
    int a4;
    HbNode *head;
} HbList;

unsigned int sHash_Text(const char *text) __asm__("FUN_0000be80");
int sRkList_Remove(HbList *l, HbNode *key) __asm__("FUN_0000bffc");
int sHashList_RemoveByName(HbList *l, const char *name) __asm__("FUN_0000c230");

int sHashList_RemoveByName(HbList *l, const char *name)
{
    int ret = 3;
    HbNode *prev = NULL;
    HbNode *cur = prev;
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
                    ret = 0;
                }
            }
            if (ret != 0) {
                prev = cur;
                cur = prev->next;
            }
        }
        if (ret == 0 && cur != NULL) {
            if (prev != NULL) {
                ret = sRkList_Remove(l, cur);
                if (ret == 0) {
                    if (prev == cur) {
                        l->head = prev->next;
                    } else {
                        prev->next = cur->next;
                    }
                    MemMgr_Free__(l->mem, cur);
                    MemMgr_Free__(l->mem, &cur);
                }
            }
        }
    }
    return ret;
}
