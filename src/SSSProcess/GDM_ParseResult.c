/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GcfNode {
    struct GcfNode *next;
    const char *name;
    int f8;
    int f12;
    int type;
    int value;
};

struct GcfCmd {
    const char *name;
};

struct GcfMsg {
    int kind;
    int f4;
    int id;
    struct GcfCmd *cmd;
    int f16;
    const char *event;
    void *fields;
};

int GCFParse_Parse(void *parser, const char *msg, struct GcfMsg **gcf);
int GCFParse_FreeGCFStruct(void *parser, struct GcfMsg *gcf);
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node);
int GdmRes_GetResult(void *res, int id, int **vals) __asm__("FUN_080a8040");
int GdmRes_SetEvent(void *res, int idx) __asm__("FUN_080a8224");
int GdmDb_FindResult(void *db, const char *name) __asm__("FUN_080533a4");
int GdmDb_GetParamCount(void *db, int idx) __asm__("FUN_080536ca");
const char *GdmDb_GetParamName(void *db, int idx, int i) __asm__("FUN_0805380e");
int GdmDb_GetParamEntry(void *db, int idx, int i) __asm__("FUN_080537b4");
int GdmDb_FindEvent(void *db, const char *name) __asm__("FUN_08053bd0");
int GdmDict_GetType(void *dict, int entry) __asm__("FUN_08053944");
int GdmDict_GetEnum(void *dict, int entry, const char *name) __asm__("FUN_08053868");
int GcfGdm_ParseBool(const char *s) __asm__("FUN_0804f314");
void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
void GDM_AppendError(struct Gdm *g, const char *s) __asm__("FUN_0804f424");
void GDM_SetError(struct Gdm *g, const char *s) __asm__("FUN_0804f5e4");
int GDM_CreateString(struct Gdm *g, int *out, const char *s) __asm__("FUN_0804f464");
int GDM_ParseRanges(struct Gdm *g, struct GcfNode *msg, int *out) __asm__("FUN_0804fa24");
int GDM_ParseValue(struct Gdm *g, struct GcfNode *n, int *out, int idx) __asm__("FUN_0804fbfc");
void GDM_SetParseError(struct Gdm *g, void *parser, struct GcfMsg *msg) __asm__("FUN_0804fff0");

extern const char str_invalidEnum[] __asm__("s_0811c1a4");
extern const char str_invalidBool[] __asm__("s_0811c1b4");
extern const char str_invalidType[] __asm__("s_0811c1c4");

static int GDM_ParseResultParams(struct Gdm *g, struct GcfMsg *gcf)
{
    int *vals = 0;
    int *p;
    struct GcfNode *node = 0;
    int ret = 0;
    int i, idx, n, r, e, v, rc;
    const char *name;

    if (g == 0) {
        ret = 7;
    } else if (gcf == 0) {
        GDM_SetLastError(g, 7, 0);
        ret = 7;
    } else if ((rc = GdmRes_GetResult(g->f0, gcf->id, &vals)) != 0) {
        GDM_SetLastError(g, rc, 2);
        ret = 14;
    } else if ((idx = GdmDb_FindResult(g->f8, gcf->cmd->name)) < 0) {
        GDM_SetError(g, gcf->cmd->name);
        GDM_SetLastError(g, 11, 1);
        ret = 11;
    } else {
        p = vals;
        n = GdmDb_GetParamCount(g->f8, idx);
        for (i = 0; i < n && ret == 0; i++) {
            name = GdmDb_GetParamName(g->f8, idx, i);
            if (name == 0) {
                GDM_SetError(g, gcf->cmd->name);
                GDM_SetLastError(g, 11, 1);
                ret = 11;
            } else {
                r = GCFStruct_GetNextFV4Name(gcf->fields, name, &node);
                if (r != 0 || node == 0) {
                    GDM_SetError(g, name);
                    if (r == 4)
                        GDM_SetLastError(g, 19, 4);
                    else
                        GDM_SetLastError(g, r, 4);
                    ret = 18;
                } else {
                    e = GdmDb_GetParamEntry(g->f8, idx, i);
                    switch (GdmDict_GetType(g->f8, e)) {
                    case 1:
                        if (node->type == 3) {
                            *p = node->value;
                        } else {
                            GDM_SetError(g, node->name);
                            GDM_SetLastError(g, 21, 0);
                            ret = 18;
                        }
                        p++;
                        break;
                    case 2:
                        if (node->type == 1) {
                            v = GcfGdm_ParseBool((const char *)node->value);
                            if (v > 0) {
                                *p = 1;
                            } else if (v == 0) {
                                *p = 0;
                            } else {
                                GDM_SetError(g, node->name);
                                GDM_AppendError(g, str_invalidBool);
                                GDM_AppendError(g, (const char *)node->value);
                                GDM_SetLastError(g, 22, 0);
                                ret = 18;
                            }
                        } else {
                            GDM_SetError(g, node->name);
                            GDM_SetLastError(g, 21, 0);
                            ret = 18;
                        }
                        p++;
                        break;
                    case 3:
                        if (node->type == 1) {
                            v = GdmDict_GetEnum(g->f8, e, (const char *)node->value);
                            if (v >= 0) {
                                *p = v;
                            } else {
                                GDM_SetError(g, node->name);
                                GDM_AppendError(g, str_invalidEnum);
                                GDM_AppendError(g, (const char *)node->value);
                                GDM_SetLastError(g, 22, 0);
                                ret = 18;
                            }
                        } else {
                            GDM_SetError(g, node->name);
                            GDM_SetLastError(g, 21, 0);
                            ret = 18;
                        }
                        p++;
                        break;
                    case 5:
                        if (node->type == 2) {
                            GDM_SetError(g, node->name);
                            ret = GDM_CreateString(g, p, (const char *)node->value);
                        } else {
                            GDM_SetError(g, node->name);
                            GDM_SetLastError(g, 21, 0);
                            ret = 18;
                        }
                        p++;
                        break;
                    case 6:
                        if (node->type == 5) {
                            GDM_SetError(g, node->name);
                            ret = GDM_ParseRanges(g, node, p);
                        } else {
                            GDM_SetError(g, node->name);
                            GDM_SetLastError(g, 21, 0);
                            ret = 18;
                        }
                        p++;
                        break;
                    case 8:
                        if (node->type == 5) {
                            GDM_SetError(g, node->name);
                            ret = GDM_ParseValue(g, node, p, e);
                        } else {
                            GDM_SetError(g, node->name);
                            GDM_SetLastError(g, 21, 0);
                            ret = 18;
                        }
                        p++;
                        break;
                    default:
                        GDM_SetError(g, str_invalidType);
                        GDM_SetLastError(g, 11, 1);
                        ret = 11;
                        break;
                    }
                }
            }
            node = 0;
        }
        if (ret == 0 && g->f16 != 0) {
            ret = g->f16;
            g->f16 = 0;
        }
    }
    return ret;
}

static int GDM_ParseResultEvent(struct Gdm *g, const char *event)
{
    int ret = 0;
    int idx, r;

    if (g == 0) {
        ret = 7;
    } else if (event == 0) {
        GDM_SetLastError(g, 7, 0);
        ret = 7;
    } else if ((idx = GdmDb_FindEvent(g->f8, event)) < 0) {
        GDM_SetError(g, event);
        GDM_SetLastError(g, 11, 1);
        ret = 11;
    } else if ((r = GdmRes_SetEvent(g->f0, idx)) != 0) {
        GDM_SetLastError(g, r, 2);
        ret = 13;
    }
    return ret;
}

int GDM_ParseResult(struct Gdm *g, const char *msg, int *id) __asm__("FUN_08050f74");

int GDM_ParseResult(struct Gdm *g, const char *msg, int *id)
{
    int ret = 0;
    struct GcfMsg *gcf = 0;
    int r;

    if (g == 0 || msg == 0 || id == 0)
        return 7;
    *id = -1;
    r = GCFParse_Parse(g->parser, msg, &gcf);
    if (r != 0) {
        GDM_SetParseError(g, g->parser, gcf);
        GDM_SetLastError(g, r, 4);
        ret = 18;
    } else {
        switch (gcf->kind) {
        case 2:
            *id = gcf->id;
            ret = GDM_ParseResultParams(g, gcf);
            break;
        case 4:
            ret = GDM_ParseResultEvent(g, gcf->event);
            break;
        default:
            GDM_SetLastError(g, 7, 0);
            ret = 7;
            break;
        }
        r = GCFParse_FreeGCFStruct(g->parser, gcf);
        if (r != 0) {
            ret = 20;
            GDM_SetParseError(g, g->parser, gcf);
            GDM_SetLastError(g, r, 4);
        }
    }
    return ret;
}
