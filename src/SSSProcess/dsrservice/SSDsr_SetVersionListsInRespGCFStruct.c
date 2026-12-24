/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_AppendFV(void *msg, void *fv);
int GCFStruct_FreeFV(void *fv);
int SSDsr_SetVersionListsInRespGCFStruct(struct SSDsr *dsr, void *response, const char *version, const char *info)
    __asm__("FUN_080edc90");

extern char s_0816d554[], s_0816d584[], s_0816d5dc[], s_0816d638[], s_0816d64c[], s_0816d690[], s_0816d708[];
extern char s_0816d768[], s_0816d7fc[], s_0816d804[], s_0816d86c[], s_0816d918[], s_0816d984[], s_0816da24[];
extern char s_0816da84[], s_0816db18[], s_0816db78[], s_0816dc0c[], s_0816dc18[], s_0816dc84[], s_0816dd34[];
extern char s_0816dda8[], s_0816de50[], s_0816deb4[], s_0816df4c[], s_0816dfb4[], s_0816e050[], s_0816e098[];
extern char s_0816e114[], s_0816e128[], s_0816e16c[], s_0816e1e4[], s_0816e234[], s_0816e2b8[], s_0816e30c[];
extern char s_0816e394[], s_0816e3dc[];

int SSDsr_SetVersionListsInRespGCFStruct(struct SSDsr *dsr, void *response, const char *version, const char *info)
{
    void *def = 0;
    void *versionList = 0;
    void *infoList = 0;
    void *need = 0;
    void *needList = 0;
    int ret = 0;

    if (dsr == 0) {
        ret = 3;
    } else if (dsr->router == 0) {
        ret = 3;
    } else if (response == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816d554, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816d584);
        CDispatcher_SendError2Router(dsr->router, s_0816d5dc);
        ret = 3;
    } else {
        if (GCFStruct_InitListFV(&def, s_0816d638) != 0) {
            if (SSDsr_SetErrorMsg(dsr, s_0816d64c, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_0816d584);
            CDispatcher_SendError2Router(dsr->router, s_0816d690);
            ret = 3;
        } else if (version != 0) {
            if (GCFStruct_InitListFV(&versionList, 0) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816d708, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816d768);
                ret = 3;
            } else if (GCFStruct_AppendStringListFV(versionList, s_0816d7fc) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816d804, s_0816d7fc) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816d86c);
                ret = 3;
            } else if (GCFStruct_AppendStringListFV(versionList, version) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816d918, version) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816d984);
                ret = 3;
            } else if (GCFStruct_AppendListFV(def, versionList) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816da24, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816da84);
                ret = 3;
            } else if (info != 0) {
                if (GCFStruct_InitListFV(&infoList, 0) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816db18, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816d584);
                    CDispatcher_SendError2Router(dsr->router, s_0816db78);
                    ret = 3;
                } else if (GCFStruct_AppendStringListFV(infoList, s_0816dc0c) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816dc18, s_0816dc0c) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816d584);
                    CDispatcher_SendError2Router(dsr->router, s_0816dc84);
                    ret = 3;
                } else if (GCFStruct_AppendStringListFV(infoList, info) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816dd34, info) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816d584);
                    CDispatcher_SendError2Router(dsr->router, s_0816dda8);
                    ret = 3;
                } else if (GCFStruct_AppendListFV(def, infoList) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_0816de50, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816d584);
                    CDispatcher_SendError2Router(dsr->router, s_0816deb4);
                    ret = 3;
                }
            }
        }
        if (ret != 3 && versionList == 0) {
            if (GCFStruct_InitListFV(&versionList, 0) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816d708, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816d768);
                ret = 3;
            } else if (GCFStruct_AppendListFV(def, versionList) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816df4c, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816dfb4);
                ret = 3;
            }
        }
        if (ret != 3) {
            if (GCFStruct_AppendFV(response, def) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e050, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816e098);
                ret = 3;
            } else if (GCFStruct_InitListFV(&need, s_0816e114) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e128, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816e16c);
                ret = 3;
            } else if (GCFStruct_InitListFV(&needList, 0) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e1e4, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816e234);
                ret = 3;
            } else if (GCFStruct_AppendListFV(need, needList) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e2b8, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816e30c);
                ret = 3;
            } else if (GCFStruct_AppendFV(response, need) != 0) {
                if (SSDsr_SetErrorMsg(dsr, s_0816e394, 0) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816d584);
                CDispatcher_SendError2Router(dsr->router, s_0816e3dc);
                ret = 3;
            }
        }
        if (ret != 0) {
            if (infoList != 0) {
                GCFStruct_FreeFV(infoList);
                infoList = 0;
            }
            if (versionList != 0) {
                GCFStruct_FreeFV(versionList);
                versionList = 0;
            }
            if (def != 0) {
                GCFStruct_FreeFV(def);
                def = 0;
            }
            if (needList != 0) {
                GCFStruct_FreeFV(needList);
                needList = 0;
            }
            if (need != 0) {
                GCFStruct_FreeFV(need);
                need = 0;
            }
        }
    }
    return ret;
}
