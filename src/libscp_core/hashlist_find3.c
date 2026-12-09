#include "scp.h"

typedef struct Hash3Node {
    const char *name;
    unsigned int hash;
    int a8;
    struct Hash3Node *next;
} Hash3Node;

typedef struct Hash3Owner {
    int a0;
    Hash3Node *head;
} Hash3Owner;

unsigned int sHash_Text(const char *text) __asm__("FUN_0000be80");
int sHashList3_Find(Hash3Owner *o, const char *name, Hash3Node **out) __asm__("FUN_0000bf54");

int sHashList3_Find(Hash3Owner *o, const char *name, Hash3Node **out)
{
    int ret = 3;
    Hash3Node *n = NULL;
    unsigned int hash;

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
