/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

extern const char msg_invalid_data[] __asm__("s_082e0880");
extern const char msg_invalid_parser[] __asm__("s_082e08b0");
extern const char msg_num_failed[] __asm__("s_082e08e8");
extern const char msg_invalid_num[] __asm__("s_082e0934");
extern const char msg_get_failed[] __asm__("s_082e0968");
extern const char msg_param_failed[] __asm__("s_082e09ac");
extern const char key[] __asm__("s_082e09fc");
extern const char msg_encode_failed[] __asm__("s_082e0a04");

int DA_vcExport_Key_PHOTO(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bf920");

int DA_vcExport_Key_PHOTO(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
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
            ret = DA_vcExport_Extract_PropParam(self, pData->params, param, pParserObject->version, 71, 71);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_param_failed);
            if (pParserObject->foldState != 13) {
                StarRec_PAL_strcat(buf, key);
                StarRec_PAL_strcat(buf, param);
                StarRec_PAL_strcat(buf, da_vcColon);
            }
            ret = DA_vcExport_Encode_strcatFold(buf, value);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_encode_failed);
            if (pData->last == 1) {
                StarRec_PAL_strcat(buf, da_vcCrlf);
                StarRec_PAL_strcat(buf, da_vcCrlf);
                pParserObject->foldState = 40;
            } else
                pParserObject->foldState = 13;
        }
    }
    return ret;
}
