/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct GcfStruct {
    int type;
    int f4;
    int id;
    void *from;
    void *to;
};

struct GdmTarget {
    int id;
    int cmd;
};

int GCFStruct_Init(struct GcfStruct **out);
const char *GdmDb_GetCommandName(void *db, int cmd) __asm__("FUN_080535d0");
int GCFStruct_AddGCFAddr(void **field, const char *addr);
int GCFCreator_Create(struct GcfStruct *gcf, char **out);
int GCFStruct_FreeGCFStruct(struct GcfStruct *gcf);

static inline int fillRequest(struct GcfStruct *gcf, void *db, const char *from, struct GdmTarget *target)
{
    int ret = 0;

    if (gcf == 0 || db == 0) {
        ret = 2;
    } else {
        int id = target->id;
        const char *name = GdmDb_GetCommandName(db, target->cmd);
        if (name == 0) {
            ret = 5;
        } else if (GCFStruct_AddGCFAddr(&gcf->to, name) != 0) {
            ret = 4;
        } else if (GCFStruct_AddGCFAddr(&gcf->from, from) != 0) {
            ret = 4;
        } else {
            gcf->id = id;
            gcf->type = 3;
        }
    }
    return ret;
}

int GDM_BuildRequest(char **out, void *db, const char *from, struct GdmTarget *target) __asm__("FUN_08051f5c");

int GDM_BuildRequest(char **out, void *db, const char *from, struct GdmTarget *target)
{
    int ret = 0;
    struct GcfStruct *gcf = 0;
    char *text = 0;

    if (out == 0 || *out != 0 || db == 0 || from == 0 || target == 0) {
        ret = 2;
    } else if (GCFStruct_Init(&gcf) != 0) {
        ret = 4;
    } else {
        if (fillRequest(gcf, db, from, target) != 0) {
            ret = 4;
        } else if (GCFCreator_Create(gcf, &text) != 0) {
            ret = 4;
        } else {
            *out = text;
        }
        if (GCFStruct_FreeGCFStruct(gcf) != 0) {
            ret = 4;
        }
    }
    return ret;
}
