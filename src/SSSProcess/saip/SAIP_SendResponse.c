/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIP_GetCDispatcherHandle(struct Saip *saip, void **cdispatcher) __asm__("FUN_08097f30");

extern char s_08156c84[], s_08156cb8[], s_08156cf8[], s_08156d40[], s_08156d4c[], s_08156d54[], s_08156d6c[],
    s_08156d80[], s_08156d9c[], s_08156db8[], s_08156dcc[], s_08156de0[], s_08156df0[], s_08156e00[], s_08156e44[];

int SAIP_SendResponse(struct Saip *saip, int result, struct GCFStruct *gcf)
{
    int ret = 1;
    struct GCFStruct *resp = 0;
    void *cdispatcher = 0;
    const char *name = 0;

    if (saip == 0) {
        ret = 0;
    } else {
        SAIP_GetName(saip, &name);
        if (gcf == 0) {
            SAIP_SendError(saip, s_08156c84);
            ret = 0;
        } else if (SAIP_GetCDispatcherHandle(saip, &cdispatcher) != 1) {
            SAIP_SendError(saip, s_08156cb8);
            ret = 0;
        } else if (cdispatcher == 0) {
            ret = 0;
        } else {
            SAIP_GetName(saip, &name);
            if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
                SAIP_SendError(saip, s_08156cf8);
                ret = 0;
            }
        }
        if (ret == 1) {
            switch (result) {
#define RESP(s) \
    if (GCFStruct_AppendIdentFV(resp, s_08156d40, s) != 0) { \
        SAIP_SendError(saip, s_08156e00); \
        ret = 0; \
        GCFStruct_FreeGCFStruct(resp); \
    } \
    break
            case 0:
                ret = 0;
                GCFStruct_FreeGCFStruct(resp);
                break;
            case 1:
                RESP(s_08156d4c);
            case 2:
                RESP(s_08156d54);
            case 3:
                RESP(s_08156d6c);
            case 4:
                RESP(s_08156d80);
            case 5:
                RESP(s_08156d9c);
            case 6:
                RESP(s_08156db8);
            case 7:
                RESP(s_08156dcc);
            case 8:
                RESP(s_08156de0);
            case 9:
                RESP(s_08156df0);
            }
            if (ret == 1) {
                if (CDispatcher_SendGCFStruct2Router(cdispatcher, resp) != 0) {
                    SAIP_SendError(saip,
                                   s_08156e44);
                    GCFStruct_FreeGCFStruct(resp);
                    ret = 0;
                }
            }
        }
    }
    return ret;
}
