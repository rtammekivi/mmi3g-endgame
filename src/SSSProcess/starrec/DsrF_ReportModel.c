/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_081604c0[], s_081604c8[], s_081604d0[], s_081604e4[], s_081604f8[], s_08160508[], s_08160528[];
extern char s_0816053c[], s_08160558[], s_0816056c[], s_08160574[], s_08160580[], s_0816059c[], s_081605b0[];
extern char s_081605cc[], s_081605e0[], s_081605f8[];

int DsrF_ReportModel(int code, char *message, const char *name) __asm__("FUN_080af078");

int DsrF_ReportModel(int code, char *message, const char *name)
{
    int ret = 21;

    StarRec_PAL_strcpy(message, s_081604c0);
    switch (code) {
    case 0:
        StarRec_PAL_strcat(message, s_081604c8);
        ret = 0;
        break;
    case -1:
        StarRec_PAL_strcat(message, s_081604d0);
        ret = 45;
        break;
    case -2:
        StarRec_PAL_strcat(message, s_081604e4);
        ret = 46;
        break;
    case -3:
    case -9:
        StarRec_PAL_strcat(message, s_081604f8);
        ret = 47;
        break;
    case -4:
        StarRec_PAL_strcat(message, s_08160508);
        ret = 48;
        break;
    case -5:
    case -99:
        StarRec_PAL_strcat(message, s_08160528);
        ret = 9;
        break;
    case -6:
        StarRec_PAL_strcat(message, s_0816053c);
        ret = 49;
        break;
    case -20:
        StarRec_PAL_strcat(message, s_08160558);
        break;
    case -13:
    case -21:
        StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcat(message, s_0816056c), name), s_08160574);
        ret = 50;
        break;
    case -14:
    case -22:
        StarRec_PAL_strcat(StarRec_PAL_strcat(StarRec_PAL_strcat(message, s_0816056c), name), s_08160580);
        ret = 49;
        break;
    case -7:
        StarRec_PAL_strcat(message, s_0816059c);
        ret = 49;
        break;
    case -10:
        StarRec_PAL_strcat(message, s_081605b0);
        ret = 51;
        break;
    case -8:
        StarRec_PAL_strcat(message, s_081605cc);
        ret = 47;
        break;
    case -12:
        StarRec_PAL_strcat(message, s_081605e0);
        ret = 52;
        break;
    default:
        StarRec_PAL_strcat(message, s_081605f8);
        ret = 21;
        break;
    }
    return ret;
}
