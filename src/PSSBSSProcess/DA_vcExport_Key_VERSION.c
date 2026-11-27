/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

int VCardParam_fromStr(const char *s, int *out) __asm__("FUN_080627cc");

extern const char msg_invalid_data[] __asm__("s_082defe0");
extern const char msg_invalid_parser[] __asm__("s_082df010");
extern const char msg_num_failed[] __asm__("s_082df048");
extern const char msg_invalid_num[] __asm__("s_082df098");
extern const char msg_get_failed[] __asm__("s_082df0cc");
extern const char key[] __asm__("s_082df110");

int DA_vcExport_Key_VERSION(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080be390");

int DA_vcExport_Key_VERSION(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
{
    int ret = 0;
    int num = 0;
    char *value = 0;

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
    } else if (num != 1) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_num);
    } else if (GCFStrArray_Get(pData->values, 0, &value) != 0
               || VCardParam_fromStr(value, &pParserObject->version) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_get_failed);
    } else {
        char *buf = pParserObject->buf;
        StarRec_PAL_strcat(buf, key);
        StarRec_PAL_strcat(buf, da_vcColon);
        StarRec_PAL_strcat(buf, value);
        StarRec_PAL_strcat(buf, da_vcCrlf);
    }
    return ret;
}
