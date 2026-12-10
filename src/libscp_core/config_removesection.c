#include "scp.h"

typedef struct CsStr {
    char *buf;
    int len;
} CsStr;

typedef struct CsItem {
    int a0;
    CsStr *name;
} CsItem;

typedef struct CsNode {
    CsStr *name;
    CsItem *items;
    struct CsNode *next;
} CsNode;

typedef struct CsOwner {
    int a0;
    CsNode *head;
} CsOwner;

int dynstring_deInit(CsStr **ds);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int sConfig_RemoveEntry(void *o, const char *key) __asm__("FUN_0000e598");
int sConfig_RemoveSection(CsOwner *o, const char *key) __asm__("FUN_0000e6a0");

int sConfig_RemoveSection(CsOwner *o, const char *key)
{
    int ret = 9;
    int len = 0;
    CsNode *node, *prev;

    if (o == NULL) {
        ret = 1;
    } else {
        if (key != NULL) {
            len = StarRec_PAL_strlen(key);
        }
        node = o->head;
        prev = node;
        while (node != NULL && ret != 0) {
            if (key != NULL) {
                if (node->name != NULL) {
                    if (StarRec_PAL_strncmp(node->name->buf, key, len) == 0 && len == node->name->len) {
                        ret = 0;
                    }
                }
            } else if (node->name == NULL) {
                ret = 0;
            }
            if (ret != 0) {
                prev = node;
                node = node->next;
            }
        }
        if (ret == 0 && node != NULL) {
            if (prev == node) {
                o->head = node->next;
            } else {
                prev->next = node->next;
            }
            if (node->name != NULL) {
                if (dynstring_deInit(&node->name) != 0) {
                    ret = 3;
                }
            }
            while (node->items != NULL && ret == 0) {
                ret = sConfig_RemoveEntry(node, node->items->name->buf);
            }
            if (ret == 0) {
                internStarRec_PAL_free(node);
            }
        }
    }
    return ret;
}
