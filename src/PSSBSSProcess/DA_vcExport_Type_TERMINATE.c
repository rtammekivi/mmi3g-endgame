/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

int SysCallMgr_AbortSysCall(void *mgr, int sysCall) __asm__("FUN_0804839c");
int SysCallMgr_CreateAbrtHeader(void *hdr, int id, int request, void **out) __asm__("FUN_08046f98");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char msg_invalid_data[] __asm__("s_082de1c8");
extern const char msg_invalid_parser[] __asm__("s_082de1fc");
extern const char msg_invalid_request[] __asm__("s_082de238");
extern const char msg_abort_failed[] __asm__("s_082de274");
extern const char msg_header_failed[] __asm__("s_082de2c8");
extern const char msg_send_failed[] __asm__("s_082de31c");

int DA_vcExport_Type_TERMINATE(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject,
                               void *pSendRequest) __asm__("FUN_080bd8c8");

int DA_vcExport_Type_TERMINATE(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject,
                               void *pSendRequest)
{
    int ret = 0;
    void *gcf;

    if (self == 0 || self->owner == 0) {
        ret = 1;
    } else if (pData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_data);
    } else if (pParserObject == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_parser);
    } else if (pSendRequest == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_request);
    } else {
        StarRec_PAL_memset(pParserObject->buf, 0, 0x801);
        pParserObject->result = ret;
        if (SysCallMgr_AbortSysCall(self->sysCallMgr, self->sysCall) != 0)
            CDispatcher_SendError2Router(self->owner, msg_abort_failed);
        gcf = 0;
        if (SysCallMgr_CreateAbrtHeader(self->sysCallHdr, self->sysCallId, pParserObject->request, &gcf) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_header_failed);
        }
        if (CDispatcher_SendGCFStruct2Router(self->owner, gcf) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(self->owner, msg_send_failed);
        }
    }
    __asm__ volatile ("" : : "r"(ret));
    return ret;
}
