/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GcfNode {
    struct GcfNode *next;
    char *name;
    int f8;
    int f12;
    int type;
    union {
        int number;
        char *text;
    } value;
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

struct GdmResValue;

int GCFParse_Parse(void *parser, const char *msg, struct GcfMsg **gcf);
int GCFParse_FreeGCFStruct(void *parser, struct GcfMsg *gcf);
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node);
int GCFCreator_FreeGCFMsg(char *msg);
void *stringpool_new(void);
const char *stringpool_add(void *pool, const char *s);
void stringpool_free(void *pool);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int GdmDb_Check(void *db) __asm__("FUN_0805367e");
int GdmRes_GetVar(void *res, unsigned int scope, int position, struct GdmResValue **var) __asm__("FUN_080a52b0");
int GDM_BuildScopeReply(char **reply, void *db, struct GcfMsg *req, struct GdmResValue *var, int type,
                        const char *status) __asm__("FUN_08052a08");
void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
void GDM_AppendError(struct Gdm *g, const char *s) __asm__("FUN_0804f424");
void GDM_SetError(struct Gdm *g, const char *s) __asm__("FUN_0804f5e4");

extern const char str_ERROR[] __asm__("s_0811c1ec");
extern const char str_OK[] __asm__("s_0811c1f4");
extern const char str_scope[] __asm__("s_0811c1f8");
extern const char str_GLOBAL[] __asm__("s_0811c200");
extern const char str_DIALOG[] __asm__("s_0811c208");
extern const char str_STEP[] __asm__("s_0811c210");
extern const char str_EVENT[] __asm__("s_0811c218");
extern const char str_FUNCTION[] __asm__("s_0811c220");
extern const char str_invalidValue[] __asm__("s_0811c22c");
extern const char str_position[] __asm__("s_0811c240");
extern const char str_type[] __asm__("s_0811c24c");

static inline int GDM_ParseScope(const char *s, unsigned int *scope)
{
    int ret = 0;

    if (s == 0)
        ret = 7;
    else if (StarRec_PAL_strncmp(str_GLOBAL, s, 6) == 0)
        *scope = 0;
    else if (StarRec_PAL_strncmp(str_DIALOG, s, 6) == 0)
        *scope = 1;
    else if (StarRec_PAL_strncmp(str_STEP, s, 4) == 0)
        *scope = 2;
    else if (StarRec_PAL_strncmp(str_EVENT, s, 5) == 0)
        *scope = 3;
    else if (StarRec_PAL_strncmp(str_FUNCTION, s, 8) == 0)
        *scope = 4;
    return ret;
}

int GDM_SetScope(struct Gdm *g, const char *msg, char **out) __asm__("FUN_080505e8");

int GDM_SetScope(struct Gdm *g, const char *msg, char **out)
{
    struct GcfMsg *gcf = 0;
    struct GcfNode *node = 0;
    void *pool = 0;
    unsigned int scope = 0;
    int type = 0;
    struct GdmResValue *var = 0;
    int ret = 0;
    char *reply = 0;
    int position;
    const char *status;

    if (g == 0 || msg == 0 || out == 0 || *out != 0) {
        ret = 7;
    } else if (GCFParse_Parse(g->parser, msg, &gcf) != 0) {
        ret = 18;
    } else {
        pool = stringpool_new();
        if (pool == 0) {
            ret = 1;
        } else {
            if (GdmDb_Check(g->f8) < 0) {
                ret = 10;
            } else if (GCFStruct_GetNextFV4Name(gcf->fields, str_scope, &node) != 0 || node == 0) {
                ret = 19;
            } else if (node->type != 1) {
                GDM_SetError(g, str_scope);
                GDM_SetLastError(g, 21, 0);
                ret = 18;
            } else if (GDM_ParseScope(node->value.text, &scope) != 0) {
                GDM_SetError(g, node->name);
                GDM_AppendError(g, str_invalidValue);
                GDM_AppendError(g, node->value.text);
                GDM_SetLastError(g, 21, 0);
                ret = 18;
            } else {
                node = 0;
                if (GCFStruct_GetNextFV4Name(gcf->fields, str_position, &node) != 0 || node == 0) {
                    ret = 19;
                } else if (node->type != 3) {
                    GDM_SetError(g, str_position);
                    GDM_SetLastError(g, 21, 0);
                    ret = 18;
                } else {
                    position = node->value.number;
                    node = 0;
                    if (GCFStruct_GetNextFV4Name(gcf->fields, str_type, &node) != 0 || node == 0) {
                        ret = 19;
                    } else if (node->type != 3) {
                        GDM_SetError(g, str_type);
                        GDM_SetLastError(g, 21, 0);
                        ret = 18;
                    } else {
                        type = node->value.number;
                        if (GdmRes_GetVar(g->f0, scope, position, &var) != 0)
                            ret = 17;
                    }
                }
            }
            if (ret != 0)
                status = stringpool_add(pool, str_ERROR);
            else
                status = stringpool_add(pool, str_OK);
            if (GDM_BuildScopeReply(&reply, g->f8, gcf, var, type, status) != 0) {
                ret = 25;
            } else {
                *out = reply;
                reply = 0;
            }
            if (reply != 0 && GCFCreator_FreeGCFMsg(reply) != 0)
                ret = 25;
            stringpool_free(pool);
        }
        if (GCFParse_FreeGCFStruct(g->parser, gcf) != 0)
            ret = 20;
    }
    return ret;
}
