#include "scp.h"

typedef struct PfxKey {
    const char *text;
    int len;
} PfxKey;

typedef struct PfxNode {
    int a0;
    PfxKey *key;
    int a8;
    struct PfxNode *next;
} PfxNode;

typedef struct PfxOwner {
    int a0;
    PfxNode *head;
} PfxOwner;

int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size);
int sPrefixList_Find(PfxOwner *o, const char *text, PfxNode **out) __asm__("FUN_0000e050");

int sPrefixList_Find(PfxOwner *o, const char *text, PfxNode **out)
{
    int ret = 0;
    int found = 0;
    PfxNode *n;
    int len;

    if (o == NULL) {
        ret = 2;
    } else if (text == NULL) {
        ret = 2;
    } else if (*text == 0) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else {
        *out = NULL;
        len = StarRec_PAL_strlen(text);
        n = o->head;
        while (n != NULL && found != 1) {
            if (StarRec_PAL_strncmp(n->key->text, text, len) == 0) {
                if (len == n->key->len) {
                    *out = n;
                    found = 1;
                }
            }
            n = n->next;
        }
    }
    return ret;
}
