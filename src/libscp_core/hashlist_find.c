#include "scp.h"

typedef struct HashNode {
    unsigned int hash;
    const char *name;
    int a8[2];
    struct HashNode *next;
} HashNode;

unsigned int sHash_Name(const char *text) __asm__("FUN_000121fc");
int sHashList_Find(void *self, HashNode *list, const char *name, HashNode **out) __asm__("FUN_00012524");

int sHashList_Find(void *self, HashNode *list, const char *name, HashNode **out)
{
    int ret = 3;
    HashNode *n = NULL;
    unsigned int hash;

    if (self == NULL) {
        ret = 2;
    } else if (list == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else {
        *out = n;
        hash = sHash_Name(name);
        n = list;
        while (n != NULL && ret != 0) {
            if (n->hash == hash) {
                if (StarRec_PAL_strcmp(n->name, name) == 0) {
                    *out = n;
                    ret = 0;
                }
            }
            if (ret != 0) {
                n = n->next;
            }
        }
    }
    return ret;
}
