#include "scp.h"

typedef struct Hash4Node {
    unsigned int hash;
    const char *name;
    int a8[7];
    struct Hash4Node *next;
} Hash4Node;

typedef struct Hash4Owner {
    int a[4];
    Hash4Node *head;
} Hash4Owner;

unsigned int sHash_Name(const char *text) __asm__("FUN_000121fc");
int sHashList4_Find(Hash4Owner *o, const char *name, Hash4Node **out) __asm__("FUN_0001222c");

int sHashList4_Find(Hash4Owner *o, const char *name, Hash4Node **out)
{
    int ret = 3;
    Hash4Node *n = NULL;
    unsigned int hash;

    if (o == NULL || name == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else {
        *out = n;
        hash = sHash_Name(name);
        n = o->head;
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
