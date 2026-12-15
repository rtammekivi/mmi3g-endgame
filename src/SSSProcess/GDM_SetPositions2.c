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

struct GcfMsg {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    void *fields;
};

int GCFParse_Parse(void *parser, const char *msg, struct GcfMsg **gcf);
int GCFParse_FreeGCFStruct(void *parser, struct GcfMsg *gcf);
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node);
int GCFCreator_FreeGCFMsg(char *msg);
void *stringpool_new(void);
const char *stringpool_add(void *pool, const char *s);
void stringpool_free(void *pool);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int GcfGdmList_Count(struct GcfNode *l, int key, int *others);
int GdmDb_Check(void *db) __asm__("FUN_0805367e");
int GdmRes_SetPositions2(void *res, unsigned int n, int *pos) __asm__("FUN_080a51b4");
int GDM_BuildStatusReply(char **reply, struct GcfMsg *req, const char *status) __asm__("FUN_08052970");
void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
void GDM_SetError(struct Gdm *g, const char *s) __asm__("FUN_0804f5e4");

extern const char str_positions[] __asm__("s_0811c1e0");
extern const char str_ERROR[] __asm__("s_0811c1ec");
extern const char str_OK[] __asm__("s_0811c1f4");

int GDM_SetPositions2(struct Gdm *g, const char *msg, char **out) __asm__("FUN_0805042c");

int GDM_SetPositions2(struct Gdm *g, const char *msg, char **out)
{
    struct GcfMsg *gcf = 0;
    struct GcfNode *node = 0;
    unsigned int n = 0;
    int rest = 0;
    int ret = 0;
    char *reply = 0;
    void *pool;
    const char *status;
    struct GcfNode *p;
    int *pos, *q;
    unsigned int i;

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
            } else if (GCFStruct_GetNextFV4Name(gcf->fields, str_positions, &node) != 0 || node == 0) {
                ret = 19;
            } else {
                p = (struct GcfNode *)node->value;
                if (p != 0) {
                    n = GcfGdmList_Count(node, 3, &rest);
                    if (n != 0) {
                        pos = internStarRec_PAL_calloc(n, 4);
                        for (i = 0; i < n; i++) {
                            while (p != 0 && p->type != 3)
                                p = p->next;
                            if (p != 0) {
                                pos[i] = p->value;
                                p = p->next;
                            }
                        }
                        if (GdmRes_SetPositions2(g->f0, n, pos) != 0)
                            ret = 16;
                        internStarRec_PAL_free(pos);
                    }
                    if (rest > 0) {
                        GDM_SetError(g, str_positions);
                        ret = 18;
                        GDM_SetLastError(g, 21, 0);
                    }
                }
            }
            if (ret != 0)
                status = stringpool_add(pool, str_ERROR);
            else
                status = stringpool_add(pool, str_OK);
            if (GDM_BuildStatusReply(&reply, gcf, status) != 0) {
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
