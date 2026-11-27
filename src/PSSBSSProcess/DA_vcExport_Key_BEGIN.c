/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

extern const char msg_invalid_data[] __asm__("s_082de45c");
extern const char msg_invalid_parser[] __asm__("s_082de48c");
extern const char msg_num_failed[] __asm__("s_082de4c4");
extern const char msg_invalid_num[] __asm__("s_082de510");
extern const char key[] __asm__("s_082de544");
extern const char key_vcard[] __asm__("s_082de450");

int DA_vcExport_Key_BEGIN(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bda80");

int DA_vcExport_Key_BEGIN(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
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
