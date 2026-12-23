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
int sVerNum_Update(VerNum *n, unsigned char major, unsigned char minor, unsigned char patch) __asm__("FUN_00031568");
int sISCore_UpdateVerNum(ISCore *c, const char *name, unsigned char major, unsigned char minor, unsigned char patch)
    __asm__("FUN_0002ccb0");

int sISCore_UpdateVerNum(ISCore *c, const char *name, unsigned char major, unsigned char minor, unsigned char patch)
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
        if (ret != 0) {
            if (ret == 6) {
                ret = sVerNum_Push(&c->t.list, name, 0, 0, 0, 0);
                if (ret == 0) {
                    n = t->list;
                }
            } else {
                ret = 7;
            }
        }
        if (ret == 0) {
            ret = sVerNum_Update(n, major, minor, patch);
        }
    }
    return ret;
}
