/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GcfNode {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    char *value;
};

struct GcfMsg {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    void *fields;
};

int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node);
int GcfGdm_SplitPath(char *path, char **dir, char **file) __asm__("FUN_0804d8c0");
int GcfGdm_SetString(char **dst, const char *src) __asm__("FUN_0804d948");

extern const char str_gddname[] __asm__("s_0811c0c4");
extern const char str_gdbname[] __asm__("s_0811c0cc");
extern const char str_timeout[] __asm__("s_0811c0d4");

int GcfGdmData_SetGddName(struct GdmData *d, struct GcfMsg *gcf) __asm__("FUN_0804eca0");

int GcfGdmData_SetGddName(struct GdmData *d, struct GcfMsg *gcf)
{
    int ret = 0;
    struct GcfNode *node = 0;
    char *dir = 0;
    char *file = 0;

    if (d == 0 || gcf == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        if (d->params == 0) {
            ret = 1;
        } else {
            if (GCFStruct_GetNextFV4Name(gcf->fields, str_gddname, &node) == 0) {
                if (GcfGdm_SplitPath(node->value, &dir, &file) != 0)
                    ret = 1;
                else if (GcfGdm_SetString(&d->params->f0, dir) != 0)
                    ret = 1;
                else if (GcfGdm_SetString(&d->params->f8, file) != 0)
                    ret = 1;
            }
            node = 0;
            dir = 0;
            file = 0;
            if (GCFStruct_GetNextFV4Name(gcf->fields, str_gdbname, &node) == 0) {
                if (GcfGdm_SplitPath(node->value, &dir, &file) != 0)
                    ret = 1;
                else if (GcfGdm_SetString(&d->params->f4, dir) != 0)
                    ret = 1;
                else if (GcfGdm_SetString(&d->params->f12, file) != 0)
                    ret = 1;
            }
            node = 0;
            if (GCFStruct_GetNextFV4Name(gcf->fields, str_timeout, &node) == 0 && node->value != 0)
                d->params->timeout = (int)node->value;
        }
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
