/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GdmText {
    void *text;
};

struct GdmTexts {
    struct GdmText **items;
    int n;
};

struct GdmFv {
    struct GdmText *name;
    unsigned int type;
    int attrib;
    struct GdmFv *next;
    struct GdmTexts *values;
    struct GdmFv *child;
};

int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_setFVAttribInteger(void *fv, int value);
int GCFStruct_AppendIdentListFV(void *list, const char *value);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_FreeFV(void *fv);
int dynstring_init(dynstring_t **ds);
int dynstring_deInit(dynstring_t **ds);
void internStarRec_PAL_free(void *p);
unsigned int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int GdmDict_IsNumeric(void *dict) __asm__("FUN_08053e20");
const char *GdmDb_GetEnumName(void *dict, int value) __asm__("FUN_08053c30");
int GDM_ToUtf8(char **out, const void *in) __asm__("FUN_08051464");

extern const char str_INVALID[] __asm__("s_0811c2c8");
extern const char str_prefix[] __asm__("s_0811c2d0");

static inline int GDM_IsInvalid(const char *s)
{
    return StarRec_PAL_strncmp(str_INVALID, s, StarRec_PAL_strlen(str_INVALID)) == 0;
}

static inline int GDM_Atoi(const char *s)
{
    int v = 0;
    int neg = 0;

    if (s != 0) {
        if (*s == '-') {
            neg = 1;
            s++;
        }
        while ((unsigned char)(*s - '0') <= 9) {
            v = v * 10 + (unsigned char)*s - '0';
            s++;
        }
    }
    return neg > 0 ? -v : v;
}

static inline int GDM_ResolveName(dynstring_t *ds, struct GdmFv *n, void *dict)
{
    int ret = 0;
    char *str = 0;
    int num;
    const char *name;

    if (dict == 0 || n == 0 || ds == 0) {
        ret = 2;
    } else if (GDM_ToUtf8(&str, n->name->text) != 0) {
        ret = 3;
    } else {
        num = GdmDict_IsNumeric(dict);
        if (!GDM_IsInvalid(str) && num == 1) {
            name = GdmDb_GetEnumName(dict, GDM_Atoi(str));
            if (name == 0)
                ret = 5;
            else if (dynstring_reset(ds) != 0)
                ret = 4;
            else if (dynstring_append(ds, name) != 0)
                ret = 4;
        } else if (dynstring_reset(ds) != 0) {
            ret = 4;
        } else if (dynstring_append(ds, str) != 0) {
            ret = 4;
        }
        if (str != 0) {
            internStarRec_PAL_free(str);
            str = 0;
        }
    }
    return ret;
}

int GDM_AppendFvList(void *list, void *dict, struct GdmFv *n) __asm__("FUN_08051640");

int GDM_AppendFvList(void *list, void *dict, struct GdmFv *n)
{
    int ret = 0;
    char *str = 0;
    void *fv = 0;
    dynstring_t *ds = 0;
    int i;
    int num;

    if (list == 0 || dict == 0) {
        ret = 2;
    } else if (dynstring_init(&ds) != 0) {
        ret = 4;
    } else {
        while (n != 0 && ret == 0) {
            ret = GDM_ResolveName(ds, n, dict);
            if (ret == 0) {
                if (GCFStruct_InitListFV(&fv, ds->str) != 0) {
                    ret = 4;
                } else {
                    if (GCFStruct_setFVAttribInteger(fv, n->attrib) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 4;
                    } else {
                        switch (n->type) {
                        case 0:
                            if (n->values != 0) {
                                for (i = 0; i < n->values->n && ret == 0;) {
                                    if (dynstring_reset(ds) != 0) {
                                        GCFStruct_FreeFV(fv);
                                        ret = 4;
                                    } else {
                                        if (GDM_ToUtf8(&str, n->values->items[i]->text) != 0) {
                                            ret = 3;
                                            GCFStruct_FreeFV(fv);
                                        } else {
                                            num = GdmDict_IsNumeric(dict);
                                            if (!GDM_IsInvalid(str) && num == 1
                                                && dynstring_append(ds, str_prefix) != 0) {
                                                GCFStruct_FreeFV(fv);
                                                ret = 4;
                                            }
                                            if (ret == 0
                                                && (dynstring_append(ds, str) != 0
                                                    || GCFStruct_AppendIdentListFV(fv, ds->str) != 0)) {
                                                GCFStruct_FreeFV(fv);
                                                ret = 4;
                                            }
                                            if (str != 0) {
                                                internStarRec_PAL_free(str);
                                                str = 0;
                                            }
                                        }
                                        i++;
                                    }
                                }
                            }
                            break;
                        case 1:
                            if (n->values != 0) {
                                for (i = 0; i < n->values->n && ret == 0; i++) {
                                    if (GDM_ToUtf8(&str, n->values->items[i]->text) != 0) {
                                        ret = 3;
                                        GCFStruct_FreeFV(fv);
                                    } else if (GCFStruct_AppendStringListFV(fv, str) != 0) {
                                        GCFStruct_FreeFV(fv);
                                        ret = 4;
                                    }
                                    if (str != 0) {
                                        internStarRec_PAL_free(str);
                                        str = 0;
                                    }
                                }
                            }
                            break;
                        case 2:
                            if (GDM_AppendFvList(fv, dict, n->child) != 0) {
                                GCFStruct_FreeFV(fv);
                                ret = 4;
                            }
                            break;
                        default:
                            ret = 6;
                            GCFStruct_FreeFV(fv);
                            break;
                        }
                    }
                    if (GCFStruct_AppendListFV(list, fv) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 4;
                    }
                }
                n = n->next;
                fv = 0;
            }
        }
    }
    if (dynstring_deInit(&ds) != 0)
        ret = 4;
    return ret;
}
