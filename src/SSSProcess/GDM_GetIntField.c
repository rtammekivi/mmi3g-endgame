/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GcfNode {
    int f0;
    int f4;
    int f8;
    int f12;
    int type;
    int value;
};

struct GcfMsg {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    void *fields;
};

int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node);
void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
void GDM_AppendError(struct Gdm *g, const char *s) __asm__("FUN_0804f424");

extern const char str_arrow[] __asm__("s_0811c158");

int GDM_GetIntField(struct Gdm *g, const char *name, int *out, struct GcfMsg *gcf) __asm__("FUN_0804f538");

int GDM_GetIntField(struct Gdm *g, const char *name, int *out, struct GcfMsg *gcf)
{
    struct GcfNode *node = 0;
    int ret = 0;
    int r;

    if (g == 0) {
        ret = 7;
    } else if (name == 0 || out == 0 || gcf == 0) {
        GDM_SetLastError(g, 7, 0);
        ret = 7;
    } else {
        r = GCFStruct_GetNextFV4Name(gcf->fields, name, &node);
        if (r != 0) {
            if (r == 4)
                GDM_SetLastError(g, 19, 4);
            else
                GDM_SetLastError(g, r, 4);
            ret = 18;
        } else if (node->type == 3) {
            *out = node->value;
        } else {
            GDM_SetLastError(g, 21, 0);
            ret = 18;
        }
        if (ret != 0) {
            GDM_AppendError(g, str_arrow);
            GDM_AppendError(g, name);
        }
    }
    return ret;
}
