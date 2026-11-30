/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

extern const char msg_invalid_data[] __asm__("s_082e0df8");
extern const char msg_invalid_parser[] __asm__("s_082e0e28");
extern const char msg_num_failed[] __asm__("s_082e0e60");
extern const char msg_invalid_num[] __asm__("s_082e0eac");
extern const char msg_get_failed[] __asm__("s_082e0ee0");
extern const char msg_param_failed[] __asm__("s_082e0f24");
extern const char key[] __asm__("s_082e0f74");
extern const char msg_encode_failed[] __asm__("s_082e0f78");

int DA_vcExport_Key_FNAME(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bfef0");

int DA_vcExport_Key_FNAME(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
{
    int ret = 0;
    int num = 0;
    char *value = 0;

    ret = 1;
    if (self != 0 && self->owner != 0) {
        if (pData == 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_invalid_data);
        } else if (pParserObject == 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_invalid_parser);
        } else if ((ret = GCFStrArray_GetNumOfItems(pData->values, &num)) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_num_failed);
        } else if (num != 1) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_invalid_num);
        } else if ((ret = GCFStrArray_Get(pData->values, 0, &value)) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_get_failed);
        } else {
            char *param = pParserObject->param;
            char *buf = pParserObject->buf;
            StarRec_PAL_memset(param, 0, 100);
            ret = DA_vcExport_Extract_PropParam(self, pData->params, param, pParserObject->version,
                                                pParserObject->charset, pParserObject->encoding);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_param_failed);
            StarRec_PAL_strcat(buf, key);
            StarRec_PAL_strcat(buf, param);
            StarRec_PAL_strcat(buf, da_vcColon);
            ret = DA_vcExport_Encode_strcat(self, buf, 0x800, value, pParserObject->charset, pParserObject->encoding);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_encode_failed);
            StarRec_PAL_strcat(buf, da_vcCrlf);
        }
    }
    return ret;
}
