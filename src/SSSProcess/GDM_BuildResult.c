/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GdmNode {
    struct GdmNode *next;
    const char *name;
    int kind;
    int timeout;
    int type;
    int value;
};

struct GdmArray {
    void **items;
};

struct GdmResult {
    void *name;
    int kind;
    int timeout;
    struct GdmResult *next;
    struct GdmArray *items;
    struct GdmResult *child;
};

struct GdmResult *GdmRes_AllocResult(void *res) __asm__("FUN_080a7f78");
struct GdmArray *GdmRes_AllocArray(void *res, int n, int f) __asm__("FUN_080a8028");
int GdmDict_IsNumeric(void *dict) __asm__("FUN_08053e20");
int GdmDict_GetId(void *dict, const char *name) __asm__("FUN_08053c80");
int GdmDict_Lookup(void *dict, void *name, int *id) __asm__("FUN_08053d00");
int GcfGdmList_Count(struct GdmNode *l, int key, int *others);
void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
void GDM_AppendError(struct Gdm *g, const char *s) __asm__("FUN_0804f424");
void GDM_SetError(struct Gdm *g, const char *s) __asm__("FUN_0804f5e4");
int GDM_CreateString(struct Gdm *g, void **out, const void *s) __asm__("FUN_0804f464");
int GDM_IntToString(struct Gdm *g, void **out, int value) __asm__("FUN_0804f354");

extern const char str_bar[] __asm__("s_0811c15c");
extern const char str_invalid[] __asm__("s_0811c160");
extern const char str_back[] __asm__("s_0811c168");

int GDM_BuildResult(struct Gdm *g, struct GdmNode *n, struct GdmResult **out) __asm__("FUN_0804f648");

int GDM_BuildResult(struct Gdm *g, struct GdmNode *n, struct GdmResult **out)
{
    int i;
    int ret = 0;
    int rest = 0;
    int id = 0;
    const char *name;
    struct GdmResult **link;
    struct GdmResult *o;
    struct GdmNode *p, *list;
    int cnt, v;

    if (g == 0 || n == 0 || out == 0 || *out != 0) {
        ret = 7;
    } else if (n->type != 5) {
        GDM_AppendError(g, str_bar);
        GDM_AppendError(g, n->name);
        ret = 18;
        GDM_SetLastError(g, 21, 0);
    } else {
        name = n->name;
        ret = 1;
        o = GdmRes_AllocResult(g->f0);
        if (o != 0) {
            *out = o;
            if (GdmDict_IsNumeric(g->f8) == 0) {
                ret = GDM_CreateString(g, &o->name, n->name);
            } else {
                v = GdmDict_GetId(g->f8, n->name);
                if (v < 0) {
                    g->f16 = 29;
                    GDM_SetError(g, n->name);
                    GDM_SetLastError(g, 29, 1);
                    ret = GDM_CreateString(g, &o->name, str_invalid);
                    o->kind = 3;
                } else {
                    ret = GDM_IntToString(g, &o->name, v);
                }
            }
            if (ret == 0) {
                o->timeout = n->kind == 3 ? n->timeout : 1000;
                list = (struct GdmNode *)n->value;
                if (list == 0) {
                    o->items = GdmRes_AllocArray(g->f0, 0, 0);
                } else {
                    p = list;
                    v = p->type;
                    link = &o->child;
                    switch (v) {
                    case 2:
                        cnt = GcfGdmList_Count(n, 2, &rest);
                        o->items = GdmRes_AllocArray(g->f0, cnt, 0);
                        o->kind = 1;
                        for (i = 0; i < cnt && ret == 0; i++) {
                            while (p != 0 && p->type != 2)
                                p = p->next;
                            if (p != 0) {
                                ret = GDM_CreateString(g, &o->items->items[i], (void *)p->value);
                                p = p->next;
                            }
                        }
                        if (rest > 0) {
                            GDM_AppendError(g, str_bar);
                            GDM_AppendError(g, name);
                            ret = 18;
                            GDM_SetLastError(g, 21, 0);
                        }
                        break;
                    case 3:
                        cnt = GcfGdmList_Count(n, 3, &rest);
                        o->items = GdmRes_AllocArray(g->f0, cnt, 0);
                        o->kind = 0;
                        for (i = 0; i < cnt && ret == 0; i++) {
                            while (p != 0 && p->type != 3)
                                p = p->next;
                            if (p != 0) {
                                ret = GDM_IntToString(g, &o->items->items[i], p->value);
                                p = p->next;
                            }
                        }
                        if (rest > 0) {
                            GDM_AppendError(g, str_bar);
                            GDM_AppendError(g, name);
                            ret = 18;
                            GDM_SetLastError(g, 21, 0);
                        }
                        break;
                    case 4:
                        cnt = GcfGdmList_Count(n, 4, &rest);
                        o->items = GdmRes_AllocArray(g->f0, cnt, 0);
                        o->kind = 0;
                        for (i = 0; i < cnt && ret == 0; i++) {
                            while (p != 0 && p->type != 4)
                                p = p->next;
                            if (p != 0) {
                                ret = GDM_IntToString(g, &o->items->items[i], p->value);
                                p = p->next;
                            }
                        }
                        if (rest > 0) {
                            GDM_AppendError(g, str_bar);
                            GDM_AppendError(g, name);
                            ret = 18;
                            GDM_SetLastError(g, 21, 0);
                        }
                        break;
                    case 1:
                        cnt = GcfGdmList_Count(n, 1, &rest);
                        o->items = GdmRes_AllocArray(g->f0, cnt, 0);
                        o->kind = 0;
                        for (i = 0; i < cnt && ret == 0; i++) {
                            while (p != 0 && p->type != 1)
                                p = p->next;
                            if (p != 0) {
                                if (GdmDict_IsNumeric(g->f8) == 1) {
                                    id = 0;
                                    if (GdmDict_Lookup(g->f8, (void *)p->value, &id) == 0) {
                                        g->f16 = 29;
                                        GDM_SetError(g, (void *)p->value);
                                        GDM_SetLastError(g, 29, 1);
                                        ret = GDM_CreateString(g, &o->items->items[i], str_invalid);
                                    } else {
                                        ret = GDM_IntToString(g, &o->items->items[i], id);
                                    }
                                } else {
                                    ret = GDM_CreateString(g, &o->items->items[i], (void *)p->value);
                                }
                                p = p->next;
                            }
                        }
                        if (rest > 0) {
                            GDM_AppendError(g, str_bar);
                            GDM_AppendError(g, name);
                            ret = 18;
                            GDM_SetLastError(g, 21, 0);
                        }
                        break;
                    case 5:
                        cnt = GcfGdmList_Count(n, 5, &rest);
                        o->kind = 2;
                        for (i = 0; i < cnt && ret == 0; i++) {
                            while (p != 0 && p->type != 5)
                                p = p->next;
                            if (p != 0) {
                                ret = GDM_BuildResult(g, p, link);
                                if (ret != 0) {
                                    GDM_AppendError(g, str_back);
                                    GDM_AppendError(g, name);
                                } else {
                                    p = p->next;
                                    link = &(*link)->next;
                                }
                            }
                        }
                        if (rest > 0) {
                            GDM_AppendError(g, str_bar);
                            GDM_AppendError(g, name);
                            ret = 18;
                            GDM_SetLastError(g, 21, 0);
                        }
                        break;
                    default:
                        ret = 24;
                        break;
                    }
                }
            }
        }
    }
    return ret;
}
