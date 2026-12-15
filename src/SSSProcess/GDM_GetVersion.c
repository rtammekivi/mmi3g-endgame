/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

struct GdmVersionInfo {
    char f0[13];
    unsigned char v[3];
    char f16[8];
};

struct GdmVersionEntry {
    const char *name;
    const char *version;
    unsigned char v[3];
};

int GCFParse_Init(void **parser);
int GCFParse_DeInit(void **parser);
int GCFParse_Parse(void *parser, const char *msg, void **gcf);
int GCFParse_FreeGCFStruct(void *parser, void *gcf);
int GCFCreator_FreeGCFMsg(char *msg);
void *stringpool_new(void);
const char *stringpool_add(void *pool, const char *s);
void stringpool_free(void *pool);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int GdmRes_GetVersion(void *res, struct GdmVersionInfo *info) __asm__("FUN_080a7fb4");
int GDM_BuildVersionReply(char **reply, void *req, struct GdmVersionEntry **list, unsigned int n, int a, int b,
                          const char *status) __asm__("FUN_08052b04");

extern const char str_ID_GCFGDM[] __asm__("s_0811c254");
extern const char str_gcfgdmVersion[] __asm__("s_0811c260");
extern const char str_ID_GDM[] __asm__("s_0811c268");
extern const char str_SSS_ERROR[] __asm__("s_0811c270");
extern const char str_SSS_OK[] __asm__("s_0811c27c");

int GDM_GetVersion(const char *msg, char **out) __asm__("FUN_08050848");

int GDM_GetVersion(const char *msg, char **out)
{
    struct GdmVersionInfo info;
    void *parser = 0;
    void *gcf = 0;
    struct GdmVersionEntry *ent = 0;
    unsigned int n = 0;
    struct GdmVersionEntry **list = 0;
    int ret = 0;
    char *reply = 0;
    unsigned int i;
    unsigned int cnt = 2;
    void *pool;
    const char *status;

    if (msg == 0 || out == 0 || *out != 0) {
        ret = 7;
    } else if (GCFParse_Init(&parser) != 0) {
        ret = 3;
    } else {
        if (GCFParse_Parse(parser, msg, &gcf) != 0) {
            ret = 18;
        } else {
            pool = stringpool_new();
            if (pool == 0) {
                ret = 1;
            } else {
                if (GdmRes_GetVersion(0, &info) != 0) {
                    ret = 15;
                } else if ((list = internStarRec_PAL_calloc(cnt, 4)) == 0) {
                    ret = 1;
                } else if ((ent = internStarRec_PAL_calloc(cnt, 12)) == 0) {
                    ret = 1;
                } else {
                    ent[0].name = stringpool_add(pool, str_ID_GCFGDM);
                    ent[0].version = stringpool_add(pool, str_gcfgdmVersion);
                    ent[1].name = stringpool_add(pool, str_ID_GDM);
                    ent[1].version = 0;
                    ent[1].v[0] = info.v[0];
                    ent[1].v[1] = info.v[1];
                    ent[1].v[2] = info.v[2];
                    for (i = 0; i < cnt; i++)
                        list[i] = &ent[i];
                    n = cnt;
                }
                if (ret != 0)
                    status = stringpool_add(pool, str_SSS_ERROR);
                else
                    status = stringpool_add(pool, str_SSS_OK);
                if (GDM_BuildVersionReply(&reply, gcf, list, n, 0, 0, status) != 0) {
                    ret = 25;
                } else {
                    *out = reply;
                    reply = 0;
                }
                if (reply != 0 && GCFCreator_FreeGCFMsg(reply) != 0)
                    ret = 25;
                if (list != 0)
                    internStarRec_PAL_free(list);
                if (ent != 0)
                    internStarRec_PAL_free(ent);
                stringpool_free(pool);
            }
            if (GCFParse_FreeGCFStruct(parser, gcf) != 0)
                ret = 20;
        }
        if (GCFParse_DeInit(&parser) != 0)
            ret = 20;
    }
    return ret;
}
