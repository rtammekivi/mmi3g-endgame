#include "scp.h"

typedef struct HalNode {
    char *name;
    unsigned int hash;
    void *target;
    struct HalNode *next;
} HalNode;

typedef struct HalList {
    void *mem;
    HalNode *head;
} HalList;

unsigned int sHash_Text(const char *text) __asm__("FUN_0000be80");
int sHashList2_Find(HalList *l, const char *name, HalNode **out) __asm__("FUN_0000beac");
int sHashList3_Find(HalList *l, const char *name, HalNode **out) __asm__("FUN_0000bf54");
int sHashList_AddAlias(HalList *l, const char *name, const char *target) __asm__("FUN_0000c328");

int sHashList_AddAlias(HalList *l, const char *name, const char *target)
{
    int ret = 0;
    HalNode *found = NULL;
    HalNode *node = NULL;

    if (l == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else if (*name == 0) {
        ret = 2;
    } else if (target == NULL) {
        ret = 2;
    } else if (*target == 0) {
        ret = 2;
    } else {
        ret = sHashList3_Find(l, name, &node);
        switch (ret) {
        case 3:
            ret = sHashList2_Find(l, target, &found);
            break;
        case 0:
            ret = 12;
            break;
        }
        if (ret == 0) {
            node = MemMgr_Calloc(l->mem, 16, NULL);
            if (node == NULL) {
                ret = 5;
            } else {
                node->name = MemMgr_Calloc(l->mem, StarRec_PAL_strlen(name) + 1, NULL);
                if (node->name == NULL) {
                    ret = 5;
                } else {
                    StarRec_PAL_strcpy(node->name, name);
                    node->hash = sHash_Text(name);
                    node->target = found;
                    node->next = l->head;
                    l->head = node;
                }
            }
            if (ret != 0) {
                if (node != NULL) {
                    if (node->name != NULL) {
                        MemMgr_Free__(l->mem, node);
                    }
                    MemMgr_Free__(l->mem, &node);
                }
            }
        }
    }
    return ret;
}
