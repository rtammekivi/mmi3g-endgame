/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

int SysCallMgr_AbortSysCall(void *mgr, int sysCall) __asm__("FUN_0804839c");
int SysCallMgr_CreateAbrtHeader(void *hdr, int id, int request, void **out) __asm__("FUN_08046f98");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DataAccess_DeviceData_VCExportEvent(struct DA_Instance *self, int event) __asm__("FUN_080c0874");

extern const char msg_invalid_data[] __asm__("s_082e1dcc");
extern const char msg_invalid_parser[] __asm__("s_082e1dfc");
extern const char msg_abort_failed[] __asm__("s_082e1e34");
extern const char msg_header_failed[] __asm__("s_082e1e84");
extern const char msg_send_failed[] __asm__("s_082e1ed0");
extern const char msg_event_failed[] __asm__("s_082e1f20");

int DA_vcExport_Key_ERROR(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080c094c");

int DA_vcExport_Key_ERROR(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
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
    } else {
        if (SysCallMgr_AbortSysCall(self->sysCallMgr, self->sysCall) != 0)
            CDispatcher_SendError2Router(self->owner, msg_abort_failed);
        gcf = 0;
        if (pParserObject->request != 0) {
            if (SysCallMgr_CreateAbrtHeader(self->sysCallHdr, self->sysCallId, pParserObject->request, &gcf) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_header_failed);
            }
            if (CDispatcher_SendGCFStruct2Router(self->owner, gcf) != 0) {
                ret = 1;
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(self->owner, msg_send_failed);
            }
        } else {
            if (DataAccess_DeviceData_VCExportEvent(self, 3) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_event_failed);
            }
            self->parser->pending = 0;
        }
    }
    return ret;
}
