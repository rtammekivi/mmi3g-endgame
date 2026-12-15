/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GdmVersionEntry {
    const char *name;
    const char *version;
    unsigned char v[3];
};

int dynstring_init(dynstring_t **ds);
int dynstring_deInit(dynstring_t **ds);
int dynstring_reset(dynstring_t *ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_AppendStringListFV(void *list, const char *s);
int GCFStruct_AppendListFV(void *list, void *ent);
int GCFStruct_AppendFV(void *resp, void *list);
int GCFStruct_FreeFV(void *fv);

extern const char str_version_fmt[] __asm__("s_0811c2bc");

int GDM_AppendVersionList(void *resp, const char *name, struct GdmVersionEntry **list, unsigned int n)
    __asm__("FUN_080514ec");

int GDM_AppendVersionList(void *resp, const char *name, struct GdmVersionEntry **list, unsigned int n)
{
    int ret = 0;
    dynstring_t *ds = 0;
    void *lst = 0;
    void *ent = 0;
    unsigned int i;

    if (resp == 0 || name == 0) {
        ret = 2;
    } else if (dynstring_init(&ds) != 0 || GCFStruct_InitListFV(&lst, name) != 0) {
        ret = 4;
    } else {
        i = 0;
        do {
            if (GCFStruct_InitListFV(&ent, 0) != 0) {
                ret = 4;
            } else {
                if (list != 0 && list[i] != 0) {
                    if (list[i]->name == 0 || GCFStruct_AppendStringListFV(ent, list[i]->name) != 0
                        || (list[i]->version != 0 ? GCFStruct_AppendStringListFV(ent, list[i]->version) != 0
                            : (dynstring_reset(ds) != 0
                               || dynstring_append(ds, str_version_fmt, list[i]->v[0], list[i]->v[1], list[i]->v[2]) != 0
                               || GCFStruct_AppendStringListFV(ent, ds->str) != 0))) {
                        ret = 4;
                        GCFStruct_FreeFV(ent);
                    }
                }
                if (GCFStruct_AppendListFV(lst, ent) != 0) {
                    GCFStruct_FreeFV(ent);
                    ret = 4;
                }
            }
            ent = 0;
            i++;
        } while (ret == 0 && i < n);
        if (GCFStruct_AppendFV(resp, lst) != 0) {
            GCFStruct_FreeFV(lst);
            ret = 4;
        }
    }
    if (dynstring_deInit(&ds) != 0)
        ret = 4;
    return ret;
}
