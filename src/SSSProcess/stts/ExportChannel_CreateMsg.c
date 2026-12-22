/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int ExportChannel_CreateMsg(void *channel, const char *name, int type, char **out) __asm__("FUN_080e3c38");

int ExportChannel_CreateMsg(void *channel, const char *name, int type, char **out)
{
    int ret = 0;
    struct GcfMessage *gcf = 0;
    char *msg = 0;
    char *text;

    if (channel == 0)
        ret = 1;
    else if (name == 0 || out == 0 || *out != 0 || (type != 13 && type != 7 && type != 2))
        ret = 2;
    else if (GCFStruct_Init(&gcf) != 0)
        ret = 5;
    else {
        gcf->type = 5;
        gcf->priority = type;
        gcf->address = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
        if (gcf->address == 0)
            ret = 3;
        else {
            StarRec_PAL_strcpy(gcf->address, name);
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
