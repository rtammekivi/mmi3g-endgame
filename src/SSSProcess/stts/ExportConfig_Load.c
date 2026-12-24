/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_0816548c[], s_08165498[], s_081654a0[], s_081654a8[];

int GCFStruct_setFVValueString(void *fv, const char *value);
int GCFStruct_InitListFV(void **fv, const char *name);
int ExportChannel_CreateMsg(void *channel, const char *name, int type, char **out) __asm__("FUN_080e3c38");
int ExportConfig_Load(struct Chan *chan, const char *name, struct ConfigSet *set) __asm__("FUN_080e3d3c");

static inline int ExportChannel_CreateInfoMsg(struct Chan *chan, const char *name, char **out)
{
    int ret = 0;
    struct GcfMessage *gcf = 0;
    char *msg = 0;
    void *fv = 0;
    char *text;

    if (chan == 0)
        ret = 1;
    else if (name == 0 || out == 0 || *out != 0)
        ret = 2;
    else if (chan->port == 0)
        ret = 5;
    else if (GCFStruct_Init(&gcf) != 0)
        ret = 5;
    else {
        gcf->type = 5;
        gcf->priority = 1;
        gcf->address = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
        if (gcf->address == 0)
            ret = 3;
        else {
            StarRec_PAL_strcpy(gcf->address, name);
            if (GCFStruct_InitFV(&fv, s_0816548c) != 0)
                ret = 5;
            else if (GCFStruct_setFVValueString(fv, (char *)chan->port->f0[1]) != 0)
                ret = 5;
            else if (GCFStruct_AppendFV(gcf, fv) != 0)
                ret = 5;
            else
                fv = 0;
            if (GCFStruct_InitFV(&fv, s_08165498) != 0)
                ret = 5;
            else if (GCFStruct_setFVValueString(fv, (char *)chan->port->f0[3]) != 0)
                ret = 5;
            else if (GCFStruct_AppendFV(gcf, fv) != 0)
                ret = 5;
            else
                fv = 0;
            if (GCFStruct_InitFV(&fv, s_081654a0) != 0)
                ret = 5;
            else if (GCFStruct_setFVValueString(fv, (char *)chan->port->f0[2]) != 0)
                ret = 5;
            else if (GCFStruct_AppendFV(gcf, fv) != 0)
                ret = 5;
            else
                fv = 0;
            if (GCFStruct_InitListFV(&fv, s_081654a8) != 0)
                ret = 5;
            else if (GCFStruct_AppendFV(gcf, fv) != 0)
                ret = 5;
            else
                fv = 0;
            if (GCFCreator_Create(gcf, &msg) != 0)
                ret = 5;
            else {
                text = internStarRec_PAL_calloc(StarRec_PAL_strlen(msg) + 1, 1);
                if (text == 0)
                    ret = 3;
                else {
                    StarRec_PAL_strcpy(text, msg);
                    *out = text;
                }
                if (GCFCreator_FreeGCFMsg(msg) != 0)
                    ret = 5;
            }
        }
        if (GCFStruct_FreeGCFStruct(gcf) != 0)
            ret = 5;
    }
    return ret;
}

int ExportConfig_Load(struct Chan *chan, const char *name, struct ConfigSet *set)
{
    int ret = 0;

    if (chan == 0)
        ret = 1;
    else if (name == 0 || set == 0)
        ret = 2;
    else {
        if (ExportChannel_CreateMsg(chan, name, 13, &set->key) != 0)
            ret = 5;
        else if (ExportChannel_CreateInfoMsg(chan, name, &set->name) != 0)
            ret = 5;
        else if (ExportChannel_CreateMsg(chan, name, 7, &set->value) != 0)
            ret = 5;
        else if (ExportChannel_CreateMsg(chan, name, 2, &set->section) != 0)
            ret = 5;
    }
    return ret;
}
