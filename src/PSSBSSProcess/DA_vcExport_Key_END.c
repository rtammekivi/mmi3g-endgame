/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

extern const char msg_invalid_data[] __asm__("s_082de370");
extern const char msg_invalid_parser[] __asm__("s_082de39c");
extern const char msg_num_failed[] __asm__("s_082de3d0");
extern const char msg_invalid_num[] __asm__("s_082de41c");
extern const char key[] __asm__("s_082de44c");
extern const char key_vcard[] __asm__("s_082de450");

int DA_vcExport_Key_END(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bd9c8");

int DA_vcExport_Key_END(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
{
    int ret = 0;
    int num = 0;

    if (self == 0 || self->owner == 0) {
        ret = 1;
    } else if (pData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_data);
    } else if (pParserObject == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_parser);
    } else if (GCFStrArray_GetNumOfItems(pData->values, &num) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_num_failed);
    } else if (num != 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_num);
    } else {
        char *buf = pParserObject->buf;
        StarRec_PAL_strcat(buf, key);
        StarRec_PAL_strcat(buf, key_vcard);
        StarRec_PAL_strcat(buf, da_vcCrlf);
    }
    return ret;
}
