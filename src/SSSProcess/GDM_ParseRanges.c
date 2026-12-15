/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GcfNode {
    struct GcfNode *next;
    int f4;
    int f8;
    int f12;
    int type;
    void *value;
};

struct GdmRange {
    int start;
    int end;
    int conf;
    void *results;
};

struct GdmRangeList {
    struct GdmRange *items;
};

struct GdmRangeList *GdmRes_AllocRanges(void *res, int n) __asm__("FUN_080a7f94");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node);
int GDM_GetIntField(struct Gdm *g, const char *name, int *out, struct GcfNode *gcf) __asm__("FUN_0804f538");
int GDM_BuildResult(struct Gdm *g, struct GcfNode *n, void **out) __asm__("FUN_0804f648");
void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
void GDM_AppendError(struct Gdm *g, const char *s) __asm__("FUN_0804f424");

extern const char str_start[] __asm__("s_0811c16c");
extern const char str_end[] __asm__("s_0811c174");
extern const char str_conf[] __asm__("s_0811c178");
extern const char str_fv[] __asm__("s_0811c180");
extern const char str_toFv[] __asm__("s_0811c184");
extern const char str_fromFv[] __asm__("s_0811c18c");
extern const char str_listError[] __asm__("s_0811c194");

int GDM_ParseRanges(struct Gdm *g, struct GcfNode *msg, struct GdmRangeList **out) __asm__("FUN_0804fa24");

static int CountNodes(struct GcfNode *l)
{
    int n = 0;
    struct GcfNode *e;

    if (l == 0)
        n = -1;
    else
        for (e = l->value; e != 0; e = e->next)
            n++;
    return n;
}

int GDM_ParseRanges(struct Gdm *g, struct GcfNode *msg, struct GdmRangeList **out)
{
    int ret = 0;
    struct GcfNode *node = 0;
    int cnt, i, r;
    struct GcfNode *e, *p;
    struct GdmRangeList *o;
    struct GdmRange *it;
    void **link;

    if (g == 0) {
        ret = 7;
    } else if (msg == 0 || out == 0) {
        GDM_SetLastError(g, 7, 0);
        ret = 7;
    } else {
        cnt = CountNodes(msg);
        if (cnt > 0) {
            e = msg->value;
            if (e->type == 5 && ((struct GcfNode *)e->value)->type != 5) {
                o = GdmRes_AllocRanges(g->f0, cnt);
                if (o == 0) {
                    ret = 1;
                } else {
                    *out = o;
                    for (i = 0; i < cnt && ret == 0; i++, e = e->next) {
                        it = &o->items[i];
                        ret = GDM_GetIntField(g, str_start, &it->start, e);
                        if (ret == 0)
                            ret = GDM_GetIntField(g, str_end, &it->end, e);
                        if (ret == 0)
                            ret = GDM_GetIntField(g, str_conf, &it->conf, e);
                        if (ret == 0) {
                            node = 0;
                            r = GCFStruct_GetNextFV4Name(e->value, str_fv, &node);
                            if (r != 0) {
                                GDM_AppendError(g, str_toFv);
                                if (r == 4)
                                    GDM_SetLastError(g, 19, 4);
                                else
                                    GDM_SetLastError(g, r, 4);
                                ret = 18;
                            } else {
                                link = &it->results;
                                if (node->type != 5) {
                                    GDM_AppendError(g, str_toFv);
                                    GDM_SetLastError(g, 21, 0);
                                    ret = 18;
                                } else {
                                    for (p = node->value; p != 0 && ret == 0; ) {
                                        ret = GDM_BuildResult(g, p, link);
                                        if (ret != 0) {
                                            GDM_AppendError(g, str_fromFv);
                                            ret = 24;
                                        } else {
                                            link = (void **)((char *)*link + 12);
                                            p = p->next;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                GDM_AppendError(g, str_listError);
                ret = 18;
                GDM_SetLastError(g, 21, 0);
            }
        }
    }
    __asm__("" : "+r" (ret));
    return ret;
}
