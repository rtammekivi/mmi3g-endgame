/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_SetFV_Value(void *fv, int type, const char *value);
int GCFStruct_FreeFV(void *fv);
struct GCFMessage {
    struct GCFStruct header;
    int f20;
    void *body;
};

int SPMAddError(struct GCFMessage *msg, unsigned status) __asm__("FUN_0807d2a4");

extern char s_08149910[], s_0814991c[], s_08149924[], s_08149930[], s_0814993c[], s_08149954[], s_08149970[];

int SPMAddError(struct GCFMessage *msg, unsigned status)
{
    int ret = 1;

    if (msg == 0) {
        ret = 0;
    } else if (GCFStruct_InitFV(&msg->body, s_08149910) != 0) {
        ret = 0;
    } else {
        switch (status) {
        case 1:
            if (GCFStruct_SetFV_Value(msg->body, 1, s_0814991c) != 0)
                ret = 0;
            break;
        case 2:
            if (GCFStruct_SetFV_Value(msg->body, 1, s_08149924) != 0)
                ret = 0;
            break;
        case 3:
            if (GCFStruct_SetFV_Value(msg->body, 1, s_08149930) != 0)
                ret = 0;
            break;
        case 4:
            if (GCFStruct_SetFV_Value(msg->body, 1, s_0814993c) != 0)
                ret = 0;
            break;
        case 5:
            if (GCFStruct_SetFV_Value(msg->body, 1, s_08149954) != 0)
                ret = 0;
            break;
        case 6:
            if (GCFStruct_SetFV_Value(msg->body, 1, s_08149970) != 0)
                ret = 0;
            break;
        case 0:
            ret = 0;
            break;
        }
    }
    if (ret != 1 && msg != 0 && msg->body != 0) {
        GCFStruct_FreeFV(msg->body);
        msg->body = 0;
    }
    return ret;
}
