/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

int VCardParam_toStr(int v, const char **out) __asm__("FUN_08062734");

extern const char msg_noParamList[] __asm__("s_082df330");
extern const char msg_noParamStr[] __asm__("s_082df36c");
extern const char msg_numItems[] __asm__("s_082df3a8");
extern const char msg_get[] __asm__("s_082df3fc");
extern const char d_semicolon[] __asm__("d_082df445");
extern const char msg_strcat[] __asm__("s_082df44c");
extern const char str_type[] __asm__("s_082df498");
extern const char msg_paramString[] __asm__("s_082df4a0");
extern const char str_charset[] __asm__("s_082df4fc");
extern const char str_encoding[] __asm__("s_082df508");

int DA_vcExport_Extract_PropParam(struct DA_Instance *self, void *pParamList, char *dst, int version, int charset,
                                  int encoding)
{
    int ret = 0;
    int n = 0;
    char *param = 0;
    const char *charsetStr = 0;
    const char *encodingStr = 0;
    unsigned int i;

    if (self == 0)
        ret = 1;
    else if (self->owner == 0)
        ret = 1;
    else if (pParamList == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_noParamList);
    } else if (dst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_noParamStr);
    } else if (GCFStrArray_GetNumOfItems(pParamList, &n) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_numItems);
    } else {
        if (n != 0) {
            for (i = 0; i < n; i++) {
                if (GCFStrArray_Get(pParamList, i, &param) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(self->owner, msg_get);
                } else if (StarRec_PAL_strcat(dst, d_semicolon + 3) == 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(self->owner, msg_strcat);
                }
                if (version == 1) {
                    StarRec_PAL_strcat(dst, str_type);
                    StarRec_PAL_strcat(dst, param);
                } else
                    StarRec_PAL_strcat(dst, param);
            }
        }
        if (charset != 71) {
            if (VCardParam_toStr(charset, &charsetStr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_paramString);
            }
            StarRec_PAL_strcat(dst, d_semicolon + 3);
            StarRec_PAL_strcat(dst, str_charset);
            StarRec_PAL_strcat(dst, charsetStr);
        }
        if (encoding != 71) {
            if (VCardParam_toStr(encoding, &encodingStr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_paramString);
            }
            StarRec_PAL_strcat(dst, d_semicolon + 3);
            StarRec_PAL_strcat(dst, str_encoding);
            StarRec_PAL_strcat(dst, encodingStr);
        }
    }
    return ret;
}
