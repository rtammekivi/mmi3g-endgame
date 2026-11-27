/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

struct DA_vcItem {
    struct DA_Instance *inst;
    char pad04[0xc - 0x4];
    unsigned int type;
};

int DataAccess_BssOppPush_SendCall(struct DA_Instance *self, struct DA_vcParser *parser,
                                   struct DA_vcParser *pParserObject, int sysCallId) __asm__("FUN_080bc080");
int DA_vcExport_Key_BEGIN(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bda80");
int DA_vcExport_Key_END(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bd9c8");
int DA_vcExport_Key_ERROR(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080c094c");

extern const char msg_vcInvalidData[] __asm__("s_082e1f78");
extern const char msg_vcInvalidParser[] __asm__("s_082e1fa8");
extern const char msg_vcInvalidRequest[] __asm__("s_082e1fe0");
extern const char msg_vcSendCall[] __asm__("s_082e2018");
extern const char msg_vcBegin[] __asm__("s_082e2068");
extern const char msg_vcEnd[] __asm__("s_082e20b8");
extern const char msg_vcError[] __asm__("s_082e2108");

int DA_vcExport_Type_VCARD(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject,
                           int *pSendRequest) __asm__("FUN_080c0a58");

int DA_vcExport_Type_VCARD(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject,
                           int *pSendRequest)
{
    int ret = 0;

    if (self == 0 || self->owner == 0) {
        ret = 1;
    } else if (pData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_vcInvalidData);
    } else if (pParserObject == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_vcInvalidParser);
    } else if (pSendRequest == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_vcInvalidRequest);
    } else {
        StarRec_PAL_memset(pParserObject->buf, 0, 0x801);
        switch (pData->type) {
        case 0:
            pParserObject->result++;
            if (DataAccess_BssOppPush_SendCall(self, self->parser, pParserObject, self->sysCallId) != 0)
                CDispatcher_SendError2Router(self->owner, msg_vcSendCall);
            ret = DA_vcExport_Key_BEGIN(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(pData->inst->owner, msg_vcBegin);
            break;
        case 1:
            ret = DA_vcExport_Key_END(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(pData->inst->owner, msg_vcEnd);
            else
                *pSendRequest = 3;
            break;
        case 39:
            ret = DA_vcExport_Key_ERROR(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(pData->inst->owner, msg_vcError);
            break;
        }
    }
    return ret;
}
