#include "scp.h"

typedef struct LookupPair {
    void *a;
    void *b;
} LookupPair;

typedef struct LookupEntry {
    int type;
    int a4;
    LookupPair *pair;
} LookupEntry;

int sKeyList_Find(void *o, const char *text, void **out) __asm__("FUN_0000df90");
int sPrefixList_Find(void *o, const char *text, LookupEntry **out) __asm__("FUN_0000e050");
int sKeyList_Lookup(void *o, const char *prefix, const char *key, void **outA, void **outB) __asm__("FUN_0000e0f8");

int sKeyList_Lookup(void *o, const char *prefix, const char *key, void **outA, void **outB)
{
    int ret = 0;
    void *node = NULL;
    LookupEntry *entry = NULL;
    LookupPair *pair;
    void *a;
    void *b;

    if (o == NULL) {
        ret = 2;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == 0) {
        ret = 2;
    } else if (outA == NULL) {
        ret = 2;
    } else if (*outA != NULL) {
        ret = 2;
    } else if (outB == NULL) {
        ret = 2;
    } else if (*outB != NULL) {
        ret = 2;
    } else {
        if (prefix == NULL || *prefix == 0) {
            ret = sKeyList_Find(o, NULL, &node);
        } else {
            ret = sKeyList_Find(o, prefix, &node);
        }
        if (ret == 0) {
            ret = 9;
            if (node != NULL) {
                ret = sPrefixList_Find(node, key, &entry);
                if (ret == 0) {
                    if (entry != NULL && entry->type != 2) {
                        pair = entry->pair;
                        a = pair->a;
                        b = pair->b;
                        *outA = a;
                        *outB = b;
                    } else {
                        ret = 9;
                    }
                }
            }
        }
    }
    return ret;
}
