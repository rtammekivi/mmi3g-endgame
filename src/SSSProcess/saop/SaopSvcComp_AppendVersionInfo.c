/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_081552c8[], s_08155300[], s_0815534c[], s_0815539c[], s_081553f4[], s_0815544c[], s_0815549c[];

int SaopSvcComp_AppendVersionInfo(struct SaopSvcComp *comp, struct GCFStruct *resp, const char *name, const char *id,
                                  const char *value)
{
    int ret = 0;
    void *list = 0;
    void *elements = 0;

    if (comp == 0)
        ret = 1;
    else if (resp == 0 || name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081552c8);
        ret = 1;
    } else if (GCFStruct_InitListFV(&list, name) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08155300);
        ret = 1;
    } else {
        if (GCFStruct_InitListFV(&elements, 0) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0815534c);
            ret = 1;
        } else {
            if (id != 0 && value != 0) {
                if (GCFStruct_AppendStringListFV(elements, id) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0815539c);
                    ret = 1;
                } else if (GCFStruct_AppendStringListFV(elements, value) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081553f4);
                    ret = 1;
                }
            }
            if (GCFStruct_AppendListFV(list, elements) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0815544c);
                GCFStruct_FreeFV(elements);
                ret = 1;
            }
        }
        if (GCFStruct_AppendFV(resp, list) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0815549c);
            GCFStruct_FreeFV(list);
            ret = 1;
        }
    }
    return ret;
}
