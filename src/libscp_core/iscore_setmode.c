#include "scp.h"

typedef struct ISCoreT {
    int a0[10];
    unsigned int mode;
} ISCoreT;

typedef struct ISCore {
    int a0[14];
    void *names;
    int a60;
    ISCoreT t;
} ISCore;

int sNameList_Find(void *list, const char *name, void **out) __asm__("FUN_00031184");
void sISCore_SetMode(ISCore *c, const char *name, unsigned int mode) __asm__("FUN_0002d148");

void sISCore_SetMode(ISCore *c, const char *name, unsigned int mode)
{
    int ret = 0;
    void *item = NULL;
    ISCoreT *t;

    if (c == NULL) {
    } else if (name == NULL) {
    } else if (*name == 0) {
    } else if (mode > 3) {
    } else {
        ret = sNameList_Find(c->names, name, &item);
        if (ret == 6) {
            t = &c->t;
            if ((t->mode <= 1 && mode != 0) || (t->mode == 2 && mode == 3)) {
                t->mode = mode;
            }
        }
    }
}
