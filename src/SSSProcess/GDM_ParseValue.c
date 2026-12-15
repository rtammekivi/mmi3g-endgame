/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GcfNode {
    struct GcfNode *next;
    int f4;
    int f8;
    int f12;
    int type;
    int value;
};

struct GdmArray {
    int *items;
};

struct GdmArray *GdmRes_AllocArray(void *res, int n, int f) __asm__("FUN_080a8028");
int GdmDict_GetEntry(void *dict, int idx) __asm__("FUN_08053b08");
int GdmDict_GetType(void *dict, int entry) __asm__("FUN_08053944");
int GdmDict_GetEnum(void *dict, int entry, const char *name) __asm__("FUN_08053868");
int GcfGdmList_Count(struct GcfNode *l, int key, int *others);
int GcfGdm_ParseBool(const char *s) __asm__("FUN_0804f314");
void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
void GDM_AppendError(struct Gdm *g, const char *s) __asm__("FUN_0804f424");
void GDM_SetError(struct Gdm *g, const char *s) __asm__("FUN_0804f5e4");
int GDM_CreateString(struct Gdm *g, int *out, const char *s) __asm__("FUN_0804f464");
int GDM_ParseRanges(struct Gdm *g, struct GcfNode *msg, int *out) __asm__("FUN_0804fa24");

extern const char str_invalidEnum[] __asm__("s_0811c1a4");
extern const char str_invalidBool[] __asm__("s_0811c1b4");
extern const char str_invalidType[] __asm__("s_0811c1c4");

int GDM_ParseValue(struct Gdm *g, struct GcfNode *n, struct GdmArray **out, int idx) __asm__("FUN_0804fbfc");

int GDM_ParseValue(struct Gdm *g, struct GcfNode *n, struct GdmArray **out, int idx)
{
    int cnt = 0;
    int rest = 0;
    int entry;
    int ret = 0;
    int i, v, t;
    struct GcfNode *p;
    struct GdmArray *arr;

    if (g == 0 || n == 0 || out == 0 || idx < 0) {
        ret = 7;
    } else if (n->type != 5) {
        ret = 21;
    } else {
        entry = GdmDict_GetEntry(g->f8, idx);
        t = GdmDict_GetType(g->f8, entry);
        p = (struct GcfNode *)n->value;
        switch (t) {
        case 1:
            if (p != 0) {
                cnt = GcfGdmList_Count(n, 3, &rest);
                if (cnt > 0) {
                    arr = GdmRes_AllocArray(g->f0, cnt, 1);
                    *out = arr;
                    for (i = 0; i < cnt && ret == 0; i++) {
                        while (p != 0 && p->type != 3)
                            p = p->next;
                        if (p != 0) {
                            arr->items[i] = p->value;
                            p = p->next;
                        }
                    }
                }
                if (rest > 0) {
                    GDM_SetLastError(g, 21, 0);
                    ret = 18;
                }
            }
            break;
        case 3:
            if (p != 0) {
                cnt = GcfGdmList_Count(n, 1, &rest);
                if (cnt > 0) {
                    arr = GdmRes_AllocArray(g->f0, cnt, 1);
                    *out = arr;
                    for (i = 0; i < cnt && ret == 0; i++) {
                        while (p != 0 && p->type != 1)
                            p = p->next;
                        if (p != 0) {
                            v = GdmDict_GetEnum(g->f8, entry, (const char *)p->value);
                            if (v < 0) {
                                GDM_AppendError(g, str_invalidEnum);
                                GDM_AppendError(g, (const char *)p->value);
                                GDM_SetLastError(g, 22, 0);
                                ret = 18;
                            } else {
                                arr->items[i] = v;
                                p = p->next;
                            }
                        }
                    }
                }
                if (rest > 0) {
                    GDM_SetLastError(g, 21, 0);
                    ret = 18;
                }
            }
            break;
        case 2:
            if (p != 0) {
                cnt = GcfGdmList_Count(n, 1, &rest);
                if (cnt > 0) {
                    arr = GdmRes_AllocArray(g->f0, cnt, 1);
                    *out = arr;
                    for (i = 0; i < cnt && ret == 0; i++) {
                        while (p != 0 && p->type != 1)
                            p = p->next;
                        if (p != 0) {
                            v = GcfGdm_ParseBool((const char *)p->value);
                            if (v > 0) {
                                arr->items[i] = 1;
                            } else if (v == 0) {
                                arr->items[i] = 0;
                            } else {
                                GDM_AppendError(g, str_invalidBool);
                                GDM_AppendError(g, (const char *)p->value);
                                GDM_SetLastError(g, 22, 0);
                                ret = 18;
                            }
                            p = p->next;
                        }
                    }
                }
                if (rest > 0) {
                    GDM_SetLastError(g, 21, 0);
                    ret = 18;
                }
            }
            break;
        case 5:
            if (p != 0) {
                cnt = GcfGdmList_Count(n, 2, &rest);
                if (cnt > 0) {
                    arr = GdmRes_AllocArray(g->f0, cnt, 0);
                    *out = arr;
                    for (i = 0; i < cnt && ret == 0; i++) {
                        while (p != 0 && p->type != 2)
                            p = p->next;
                        if (p != 0) {
                            ret = GDM_CreateString(g, &arr->items[i], (const char *)p->value);
                            p = p->next;
                        }
                    }
                }
                if (rest > 0) {
                    GDM_SetLastError(g, 21, 0);
                    ret = 18;
                }
            }
            break;
        case 6:
            if (p != 0) {
                cnt = GcfGdmList_Count(n, 5, &rest);
                if (rest > 0) {
                    GDM_SetLastError(g, 21, 0);
                    ret = 18;
                } else if (cnt > 0) {
                    arr = GdmRes_AllocArray(g->f0, cnt, 0);
                    *out = arr;
                    for (i = 0; i < cnt && ret == 0; i++) {
                        ret = GDM_ParseRanges(g, p, &arr->items[i]);
                        p = p->next;
                    }
                }
            }
            break;
        case 8:
            if (p != 0) {
                cnt = GcfGdmList_Count(n, 5, &rest);
                if (cnt > 0) {
                    arr = GdmRes_AllocArray(g->f0, cnt, 0);
                    *out = arr;
                    for (i = 0; i < cnt && ret == 0; i++) {
                        while (p != 0 && p->type != 5)
                            p = p->next;
                        if (p != 0) {
                            ret = GDM_ParseValue(g, p, (struct GdmArray **)&arr->items[i], entry);
                            p = p->next;
                        }
                    }
                }
                if (rest > 0) {
                    GDM_SetLastError(g, 21, 0);
                    ret = 18;
                }
            }
            break;
        default:
            *out = GdmRes_AllocArray(g->f0, 0, 0);
            GDM_SetError(g, str_invalidType);
            GDM_SetLastError(g, 11, 1);
            ret = 11;
            break;
        }
    }
    return ret;
}
