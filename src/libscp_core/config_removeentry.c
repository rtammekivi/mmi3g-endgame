#include "scp.h"

typedef struct CrStr {
    char *buf;
    int len;
} CrStr;

typedef struct CrNode {
    int a0;
    CrStr *name;
    CrStr *value;
    struct CrNode *next;
} CrNode;

typedef struct CrOwner {
    int a0;
    CrNode *head;
} CrOwner;

int dynstring_deInit(CrStr **ds);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int sConfig_RemoveEntry(CrOwner *o, const char *key) __asm__("FUN_0000e598");

int sConfig_RemoveEntry(CrOwner *o, const char *key)
{
    int ret = 9;
    int len;
    CrNode *node, *prev;

    if (o == NULL) {
        ret = 2;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == 0) {
        ret = 2;
    } else {
        len = StarRec_PAL_strlen(key);
        node = o->head;
        prev = node;
        while (node != NULL && ret != 0) {
            if (StarRec_PAL_strncmp(node->name->buf, key, len) == 0 && len == node->name->len) {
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
            if (ret == 0) {
                if (node->value != NULL) {
                    if (dynstring_deInit(&node->value) != 0) {
                        ret = 3;
                    }
                }
            }
            if (ret == 0) {
                internStarRec_PAL_free(node);
            }
        }
    }
    return ret;
}
