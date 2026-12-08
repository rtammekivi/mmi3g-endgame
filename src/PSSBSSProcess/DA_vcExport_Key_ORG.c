/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

extern const char msg_invalid_data[] __asm__("s_082dffb0");
extern const char msg_invalid_parser[] __asm__("s_082dffdc");
extern const char msg_num_failed[] __asm__("s_082e0010");
extern const char msg_invalid_num[] __asm__("s_082e005c");
extern const char msg_get_failed[] __asm__("s_082e008c");
extern const char msg_param_failed[] __asm__("s_082e00cc");
extern const char key[] __asm__("s_082e011c");
extern const char msg_encode_failed[] __asm__("s_082e0120");

extern const char sep[] __asm__("s_082df448");

int DA_vcExport_Key_ORG(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bef64");

int DA_vcExport_Key_ORG(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
{
    int ret = 0;
    unsigned int num = 0;
    char *v0 = 0;
    char *v1 = 0;
    char *v2 = 0;
    char *v3 = 0;
    char *v4 = 0;

    ret = 1;
    if (self != 0 && self->owner != 0) {
        if (pData == 0) {
            CDispatcher_SendError2Router(self->owner, msg_invalid_data);
        } else if (pParserObject == 0) {
            __asm__ ("" : "+r" (ret));
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_invalid_parser);
        } else if (GCFStrArray_GetNumOfItems(pData->values, (int *)&num) != 0) {
            __asm__ ("" : "+r" (ret));
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_num_failed);
        } else {
            char *param;
            char *buf;
            __asm__ ("" : "+r" (ret));
            if (num < 2)
                CDispatcher_SendError2Router(self->owner, msg_invalid_num);
            else {
            if (GCFStrArray_Get(pData->values, 0, &v0) != 0 || GCFStrArray_Get(pData->values, 1, &v1) != 0)
                CDispatcher_SendError2Router(self->owner, msg_get_failed);
            if (num > 2 && GCFStrArray_Get(pData->values, 2, &v2) != 0)
                CDispatcher_SendError2Router(self->owner, msg_get_failed);
            if (num > 3 && GCFStrArray_Get(pData->values, 3, &v3) != 0)
                CDispatcher_SendError2Router(self->owner, msg_get_failed);
            if (num > 4 && GCFStrArray_Get(pData->values, 4, &v4) != 0)
                CDispatcher_SendError2Router(self->owner, msg_get_failed);
            }
            buf = pParserObject->buf;
            param = pParserObject->param;
            StarRec_PAL_memset(param, 0, 100);
            ret = DA_vcExport_Extract_PropParam(self, pData->params, param, pParserObject->version,
                                                pParserObject->charset, pParserObject->encoding);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_param_failed);
            StarRec_PAL_strcat(buf, key);
            StarRec_PAL_strcat(buf, param);
            StarRec_PAL_strcat(buf, da_vcColon);
            ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v0, pParserObject->charset, pParserObject->encoding);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_encode_failed);
            if (v1 != 0 && StarRec_PAL_strlen(v1) != 0) {
                StarRec_PAL_strcat(buf, sep);
                ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v1, pParserObject->charset, pParserObject->encoding);
                if (ret != 0)
                    CDispatcher_SendError2Router(self->owner, msg_encode_failed);
            }
            if (v2 != 0 && StarRec_PAL_strlen(v2) != 0) {
                StarRec_PAL_strcat(buf, sep);
                ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v2, pParserObject->charset, pParserObject->encoding);
                if (ret != 0)
                    CDispatcher_SendError2Router(self->owner, msg_encode_failed);
            }
            if (v3 != 0 && StarRec_PAL_strlen(v3) != 0) {
                StarRec_PAL_strcat(buf, sep);
                ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v3, pParserObject->charset, pParserObject->encoding);
                if (ret != 0)
                    CDispatcher_SendError2Router(self->owner, msg_encode_failed);
            }
            if (v4 != 0 && StarRec_PAL_strlen(v4) != 0) {
                StarRec_PAL_strcat(buf, sep);
                ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v4, pParserObject->charset, pParserObject->encoding);
                if (ret != 0)
                    CDispatcher_SendError2Router(self->owner, msg_encode_failed);
            }
            StarRec_PAL_strcat(buf, da_vcCrlf);
        }
    }
    return ret;
}
