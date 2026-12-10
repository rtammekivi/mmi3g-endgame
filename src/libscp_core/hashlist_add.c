#include "scp.h"

typedef struct HaNode {
    char *name;
    unsigned int hash;
    void *value;
    struct HaNode *next;
} HaNode;

typedef struct HaList {
    void *mem;
    int a4;
    HaNode *head;
} HaList;

unsigned int sHash_Text(const char *text) __asm__("FUN_0000be80");
int sHashList_Find(HaList *l, const char *name, HaNode **out) __asm__("FUN_0000beac");
int sHashList_Add(HaList *l, const char *name, void *value) __asm__("FUN_0000c0e0");

int sHashList_Add(HaList *l, const char *name, void *value)
{
    int ret = 0;
    HaNode *node = NULL;

    if (l == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else if (*name == 0) {
        ret = 2;
    } else {
        ret = sHashList_Find(l, name, &node);
        switch (ret) {
        case 3:
            ret = 0;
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
                    node->next = l->head;
                    node->value = value;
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
