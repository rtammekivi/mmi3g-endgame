#include "scp.h"

typedef struct SaveObj {
    char *name;
    int a4[6];
    struct SaveObj *next;
} SaveObj;

typedef struct SaveTracer {
    void *cfg;
    int a4;
    void *file;
    SaveObj *head;
} SaveTracer;

const char kStar[] __asm__("d_000486f4") __attribute__((visibility("hidden"), aligned(4))) = "*";
const char kMaxValue[] __asm__("d_000486f8") __attribute__((visibility("hidden"), aligned(4))) = "MaxValue";
const char kMaxElemNo[] __asm__("d_00048704") __attribute__((visibility("hidden"), aligned(4))) = "MaxElemNo";
const char kMaxElemValue[] __asm__("d_00048710") __attribute__((visibility("hidden"), aligned(4))) = "MaxElemValue";

int ConfigMgr_DeleteKey(void *c, const char *section, const char *key);
int ConfigMgr_StoreFile(void *c, void *file, const char *section, int flags);

int Tracer_Save(SaveTracer *t)
{
    int ret = 0;
    SaveObj *n;
    const char *name;
    int ok;

    if (t == NULL) {
        ret = 3;
    } else if (t->file == NULL) {
        ret = 3;
    } else {
        n = t->head;
        while (n != NULL && ret == 0) {
            name = n->name;
            if (t == NULL || name == NULL) {
                ok = 0;
            } else if (ConfigMgr_DeleteKey(t->cfg, name, kMaxValue) != 0) {
                ok = 0;
            } else if (ConfigMgr_DeleteKey(t->cfg, name, kMaxElemValue) != 0) {
                ok = 0;
            } else {
                ok = ConfigMgr_DeleteKey(t->cfg, name, kMaxElemNo) == 0;
            }
            if (!ok) {
                ret = 1;
            }
            n = n->next;
        }
    }
    if (ret == 0 && t != NULL) {
        if (ConfigMgr_StoreFile(t->cfg, t->file, kStar, 0) != 0) {
            ret = 1;
        }
    }
    return ret;
}
