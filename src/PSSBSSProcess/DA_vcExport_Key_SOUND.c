/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

extern const char msg_invalid_data[] __asm__("s_082e0a58");
extern const char msg_invalid_parser[] __asm__("s_082e0a88");
extern const char msg_num_failed[] __asm__("s_082e0ac0");
extern const char msg_param_failed[] __asm__("s_082e0b0c");
extern const char key[] __asm__("s_082e0b5c");
extern const char msg_fold_failed[] __asm__("s_082e0b64");
extern const char msg_invalid_num[] __asm__("s_082e0bb8");
extern const char msg_get_failed[] __asm__("s_082e0bec");
extern const char param_irmc[] __asm__("s_082e0c30");
extern const char msg_encode_failed[] __asm__("s_082e0c3c");

extern const char sep[] __asm__("s_082df448");

int DA_vcExport_Key_SOUND(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bfa88");

int DA_vcExport_Key_SOUND(struct DA_Instance *self, struct DA_vcProp *pData, struct DA_vcParser *pParserObject)
{
    int ret = 0;
    int num = 0;
    int nparams = 0;
    char *value = 0;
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
        } else if ((ret = GCFStrArray_GetNumOfItems(pData->values, &num)) != 0
                   || (ret = GCFStrArray_GetNumOfItems(pData->params, &nparams)) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_num_failed);
        } else {
            char *param = pParserObject->param;
            char *buf = pParserObject->buf;
            StarRec_PAL_memset(param, 0, 100);
            __asm__ ("" : : "r" (param));
            if (nparams != 0) {
            if (num != 1) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_invalid_num);
            } else
            {
                if ((ret = GCFStrArray_Get(pData->values, 0, &value)) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(self->owner, msg_get_failed);
                } else {
                    ret = DA_vcExport_Extract_PropParam(self, pData->params, param, pParserObject->version, 71, 71);
                    if (ret != 0)
                        CDispatcher_SendError2Router(self->owner, msg_param_failed);
                    if (pParserObject->foldState != 6) {
                        StarRec_PAL_strcat(buf, key);
                        StarRec_PAL_strcat(buf, param);
                        StarRec_PAL_strcat(buf, da_vcColon);
                    }
                    ret = DA_vcExport_Encode_strcatFold(buf, value);
                    if (ret != 0)
                        CDispatcher_SendError2Router(self->owner, msg_fold_failed);
                    if (pData->last == 1) {
                        StarRec_PAL_strcat(buf, da_vcCrlf);
                        StarRec_PAL_strcat(buf, da_vcCrlf);
                        pParserObject->foldState = 40;
                    } else
                        pParserObject->foldState = 6;
                }
            }
            } else if (num != 5) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_invalid_num);
            } else {
                if (GCFStrArray_Get(pData->values, 0, &v0) != 0 || GCFStrArray_Get(pData->values, 1, &v1) != 0
                    || GCFStrArray_Get(pData->values, 2, &v2) != 0 || GCFStrArray_Get(pData->values, 3, &v3) != 0
                    || GCFStrArray_Get(pData->values, 4, &v4) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(self->owner, msg_get_failed);
                } else {
                    StarRec_PAL_strcat(param, sep);
                    StarRec_PAL_strcat(param, param_irmc);
                    ret = DA_vcExport_Extract_PropParam(self, pData->params, param, pParserObject->version,
                                                        pParserObject->charset, pParserObject->encoding);
                    if (ret != 0)
                        CDispatcher_SendError2Router(self->owner, msg_param_failed);
                    StarRec_PAL_strcat(buf, key);
                    StarRec_PAL_strcat(buf, param);
                    StarRec_PAL_strcat(buf, da_vcColon);
                    ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v0, pParserObject->charset,
                                                    pParserObject->encoding);
                    if (ret != 0)
                        CDispatcher_SendError2Router(self->owner, msg_encode_failed);
                    StarRec_PAL_strcat(buf, sep);
                    ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v1, pParserObject->charset,
                                                    pParserObject->encoding);
                    if (ret != 0)
                        CDispatcher_SendError2Router(self->owner, msg_encode_failed);
                    StarRec_PAL_strcat(buf, sep);
                    ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v2, pParserObject->charset,
                                                    pParserObject->encoding);
                    if (ret != 0)
                        CDispatcher_SendError2Router(self->owner, msg_encode_failed);
                    StarRec_PAL_strcat(buf, sep);
                    ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v3, pParserObject->charset,
                                                    pParserObject->encoding);
                    if (ret != 0)
                        CDispatcher_SendError2Router(self->owner, msg_encode_failed);
                    StarRec_PAL_strcat(buf, sep);
                    ret = DA_vcExport_Encode_strcat(self, buf, 0x800, v4, pParserObject->charset,
                                                    pParserObject->encoding);
                    if (ret != 0)
                        CDispatcher_SendError2Router(self->owner, msg_encode_failed);
                    StarRec_PAL_strcat(buf, da_vcCrlf);
                }
            }
        }
    }
    return ret;
}
