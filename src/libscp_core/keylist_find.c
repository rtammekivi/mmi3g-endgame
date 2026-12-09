#include "scp.h"

typedef struct KeyText {
    const char *text;
    int len;
} KeyText;

typedef struct KeyNode {
    KeyText *key;
    int a4;
    struct KeyNode *next;
} KeyNode;

typedef struct KeyOwner {
    int a0;
    KeyNode *head;
} KeyOwner;

int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size);
int sKeyList_Find(KeyOwner *o, const char *text, KeyNode **out) __asm__("FUN_0000df90");

int sKeyList_Find(KeyOwner *o, const char *text, KeyNode **out)
{
    int ret = 0;
    int found = 0;
    KeyNode *n;
    KeyText *k;

    if (o == NULL) {
        ret = 1;
    } else if (out == NULL) {
        ret = 2;
    } else {
        *out = NULL;
        n = o->head;
        while (n != NULL && found != 1) {
            if (text != NULL) {
                k = n->key;
                if (k != NULL) {
                    if (StarRec_PAL_strncmp(k->text, text, StarRec_PAL_strlen(text)) == 0) {
                        if (StarRec_PAL_strlen(text) == n->key->len) {
                            *out = n;
                            found = 1;
                        }
                    }
                }
            } else if (n->key == NULL) {
                *out = n;
                found = 1;
            }
            n = n->next;
        }
    }
    return ret;
}
