#include "scp.h"

typedef struct VerNum {
    char *name;
    unsigned int kind;
    unsigned char major;
    unsigned char minor;
    unsigned char patch;
    int a12;
    struct VerNum *next;
} VerNum;

int sVerNum_Push(VerNum **pp, const char *name, unsigned int kind, unsigned char major, unsigned char minor,
                 unsigned char patch) __asm__("FUN_000313f8");

int sVerNum_Push(VerNum **pp, const char *name, unsigned int kind, unsigned char major, unsigned char minor,
                 unsigned char patch)
{
    int ret = 0;
    VerNum *n;

    if (pp == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (kind > 1) {
        ret = 1;
    } else {
        n = internStarRec_PAL_calloc(1, 20);
        if (n == NULL) {
            ret = 5;
        } else {
            n->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
            if (n->name == NULL) {
                ret = 5;
            } else {
                StarRec_PAL_strcpy(n->name, name);
                n->major = major;
                n->kind = kind;
                n->minor = minor;
                n->patch = patch;
                n->next = *pp;
                *pp = n;
                n = NULL;
            }
            if (ret != 0) {
                if (n != NULL) {
                    if (n->name != NULL) {
                        internStarRec_PAL_free(n->name);
                    }
                    internStarRec_PAL_free(n);
                }
            }
        }
    }
    return ret;
}
