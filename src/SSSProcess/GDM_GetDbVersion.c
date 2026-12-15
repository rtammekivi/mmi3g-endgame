/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct GdmVersionEntry {
    const char *name;
    const char *version;
    unsigned char v[3];
};

struct GcfNode {
    struct GcfNode *next;
    int f4;
    int f8;
    int f12;
    int type;
    char *value;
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

int strcmp(const char *a, const char *b);
int GCFParse_Init(void **parser);
int GCFParse_DeInit(void **parser);
int GCFParse_Parse(void *parser, const char *msg, struct GcfMsg **gcf);
int GCFParse_FreeGCFStruct(void *parser, struct GcfMsg *gcf);
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node);
int GCFCreator_FreeGCFMsg(char *msg);
void *stringpool_new(void);
const char *stringpool_add(void *pool, const char *s);
void stringpool_free(void *pool);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int GdmDb_OpenFile(void **out, const char *path) __asm__("FUN_08052f5c");
int GdmDb_Free(void **pdb) __asm__("FUN_08052d1c");
unsigned int GdmDb_GetNumCpd(void *db) __asm__("FUN_08053d8c");
struct GdmVersionEntry **GdmDb_GetCpd(void *db) __asm__("FUN_08053da4");
unsigned int GdmDb_GetNumGrd(void *db) __asm__("FUN_08053dbc");
struct GdmVersionEntry **GdmDb_GetGrd(void *db) __asm__("FUN_08053dd4");
const char *GdmDb_GetInfo(void *db) __asm__("FUN_08053dec");
const char *GdmDb_GetGuid(void *db) __asm__("FUN_08053e06");
int GDM_BuildVersionReply(char **reply, struct GcfMsg *req, struct GdmVersionEntry **list, unsigned int n,
                          struct GdmVersionEntry **list2, unsigned int n2, const char *status)
    __asm__("FUN_08052b04");

extern const char str_gddname[] __asm__("s_0811c284");
extern const char str_ID_PROJ[] __asm__("s_0811c28c");
extern const char str_ID_CPD[] __asm__("s_0811c294");
extern const char str_ID_GRD[] __asm__("s_0811c29c");
extern const char str_ID_GDM[] __asm__("s_0811c268");
extern const char str_ID_GUID[] __asm__("s_0811c2a4");
extern const char str_SSS_ERROR[] __asm__("s_0811c270");
extern const char str_SSS_OK[] __asm__("s_0811c27c");

int GDM_GetDbVersion(const char *msg, char **out) __asm__("FUN_08050a2c");

int GDM_GetDbVersion(const char *msg, char **out)
{
    void *parser = 0;
    struct GcfMsg *gcf = 0;
    struct GcfNode *node = 0;
    void *db = 0;
    void *pool;
    unsigned int ncpd;
    struct GdmVersionEntry *ent = 0;
    struct GdmVersionEntry **cpd = 0;
    struct GdmVersionEntry **grd = 0;
    unsigned int n2 = 0;
    struct GdmVersionEntry **list = 0;
    struct GdmVersionEntry **list2 = 0;
    int ret = 0;
    char *reply = 0;
    unsigned int n = 0;
    unsigned int ngrd;
    unsigned int nent = 1;
    unsigned int nent2 = 4;
    const char *info;
    const char *status;
    unsigned int i;
    int r;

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
                if (GCFStruct_GetNextFV4Name(gcf->fields, str_gddname, &node) != 0 || node == 0) {
                    ret = 19;
                } else if (strcmp(node->value, "") == 0) {
                    ret = 2;
                } else if ((r = GdmDb_OpenFile(&db, node->value)) != 0 || db == 0) {
                    if (r == 5 || r == 6)
                        ret = 8;
                    else if (r == 4)
                        ret = 9;
                    else
                        ret = 2;
                } else {
                    ncpd = GdmDb_GetNumCpd(db);
                    ngrd = GdmDb_GetNumGrd(db);
                    if ((ent = internStarRec_PAL_calloc(nent + nent2, 12)) == 0) {
                        ret = 1;
                    } else if ((list2 = internStarRec_PAL_calloc(ngrd + nent2, 4)) == 0) {
                        ret = 1;
                    } else if ((list = internStarRec_PAL_calloc(ncpd + nent, 4)) == 0) {
                        ret = 1;
                    } else if ((info = GdmDb_GetInfo(db)) == 0) {
                        ret = 11;
                    } else if (ncpd != 0 && (cpd = GdmDb_GetCpd(db)) == 0) {
                        ret = 11;
                    } else if (ngrd != 0 && (grd = GdmDb_GetGrd(db)) == 0) {
                        ret = 11;
                    } else {
                        ent[0].name = stringpool_add(pool, str_ID_PROJ);
                        ent[0].version = stringpool_add(pool, info);
                        ent[1].name = stringpool_add(pool, str_ID_CPD);
                        ent[1].version = 0;
                        ent[1].v[0] = info[6];
                        ent[1].v[1] = info[7];
                        ent[1].v[2] = 0;
                        ent[2].name = stringpool_add(pool, str_ID_GRD);
                        ent[2].version = 0;
                        ent[2].v[0] = info[8];
                        ent[2].v[1] = info[9];
                        ent[2].v[2] = 0;
                        ent[3].name = stringpool_add(pool, str_ID_GDM);
                        ent[3].version = 0;
                        ent[3].v[0] = info[10];
                        ent[3].v[1] = info[11];
                        ent[3].v[2] = info[12];
                        ent[4].name = stringpool_add(pool, str_ID_GUID);
                        ent[4].version = stringpool_add(pool, GdmDb_GetGuid(db));
                        if (ngrd != 0 && grd != 0)
                            for (i = 0; i < ngrd; i++)
                                list2[i] = grd[i];
                        for (i = 0; i < nent2; i++)
                            list2[ngrd + i] = &ent[i];
                        if (ncpd != 0 && cpd != 0)
                            for (i = 0; i < ncpd; i++)
                                list[i] = cpd[i];
                        for (i = 0; i < nent; i++)
                            list[ncpd + i] = &ent[nent2 + i];
                        n2 = ngrd + nent2;
                        n = ncpd + nent;
                    }
                }
                if (ret != 0)
                    status = stringpool_add(pool, str_SSS_ERROR);
                else
                    status = stringpool_add(pool, str_SSS_OK);
                if (GDM_BuildVersionReply(&reply, gcf, list, n, list2, n2, status) != 0) {
                    ret = 25;
                } else {
                    *out = reply;
                    reply = 0;
                }
                if (reply != 0 && GCFCreator_FreeGCFMsg(reply) != 0)
                    ret = 25;
                if (list != 0)
                    internStarRec_PAL_free(list);
                if (list2 != 0)
                    internStarRec_PAL_free(list2);
                if (ent != 0)
                    internStarRec_PAL_free(ent);
                if (db != 0 && GdmDb_Free(&db) != 0)
                    ret = 11;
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
