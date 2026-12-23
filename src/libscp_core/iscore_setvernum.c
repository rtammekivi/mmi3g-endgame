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

typedef struct ISCoreT {
    int a0[4];
    VerNum *list;
} ISCoreT;

typedef struct ISCore {
    int a0[16];
    ISCoreT t;
} ISCore;

int sVerNum_Find(VerNum *list, const char *name, VerNum **out) __asm__("FUN_000314e8");
int sVerNum_Push(VerNum **pp, const char *name, unsigned int kind, unsigned char major, unsigned char minor,
                 unsigned char patch) __asm__("FUN_000313f8");
int sISCore_SetVerNum(ISCore *c, const char *name, unsigned char major, unsigned char minor, unsigned char patch)
    __asm__("FUN_0002cc00");

int sISCore_SetVerNum(ISCore *c, const char *name, unsigned char major, unsigned char minor, unsigned char patch)
{
    int ret = 0;
    VerNum *n = NULL;
    ISCoreT *t;

    ret = 1;
    if (c == NULL) {
    } else if (name == NULL) {
    } else if (*name == 0) {
    } else {
        t = &c->t;
        ret = sVerNum_Find(t->list, name, &n);
        switch (ret) {
        case 0:
            if (n->kind == 0) {
                n->major = major;
                n->minor = minor;
                n->patch = patch;
                n->kind = 1;
                break;
            }
            ret = 7;
            break;
        case 6:
            ret = sVerNum_Push(&c->t.list, name, 1, major, minor, patch);
            break;
        default:
            ret = 7;
            break;
        }
    }
    return ret;
}
