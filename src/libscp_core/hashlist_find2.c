#include "scp.h"

typedef struct Hash2Node {
    const char *name;
    unsigned int hash;
    int a8;
    struct Hash2Node *next;
} Hash2Node;

typedef struct Hash2Owner {
    int a[2];
    Hash2Node *head;
} Hash2Owner;

unsigned int sHash_Text(const char *text) __asm__("FUN_0000be80");
int sHashList2_Find(Hash2Owner *o, const char *name, Hash2Node **out) __asm__("FUN_0000beac");

int sHashList2_Find(Hash2Owner *o, const char *name, Hash2Node **out)
{
    int ret = 3;
    Hash2Node *n = NULL;
    unsigned int hash;
    unsigned int *hp = &hash;

    if (o == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else if (*name == 0) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else {
        *out = n;
        hash = sHash_Text(name);
        n = o->head;
        while (n != NULL && ret != 0) {
            if (hash == n->hash) {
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
