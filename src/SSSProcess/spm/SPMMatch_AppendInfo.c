/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

struct GCFListFV {
    int f0[4];
    int type;
    void *value;
};

int dynstring_init(char ***str);
int dynstring_append(char **str, const char *fmt, ...);
int dynstring_deInit(char ***str);
int GCFStruct_InitListFV(struct GCFListFV **fv, const char *name);
int GCFStruct_AppendStringListFV(struct GCFListFV *fv, const char *str);
int GCFStruct_AppendListFV(void *list, struct GCFListFV *fv);
int GCFStruct_FreeFV(struct GCFListFV *fv);
int SPMMatch_AppendInfo(struct SPMMatcher *matcher, void *list, int id, const char *name) __asm__("FUN_080797fc");

extern char s_08149290[], s_08149294[];

int SPMMatch_AppendInfo(struct SPMMatcher *matcher, void *list, int id, const char *name)
{
    struct GCFListFV *fv = 0;
    char **str = 0;
    unsigned value;
    int ret = 1;
    int err = 0;
    int res = 0;

    if (matcher == 0 || list == 0 || matcher->info == 0 || dynstring_init(&str) != 0) {
        ret = 0;
    } else {
        err = GCFStruct_InitListFV(&fv, 0);
        if (err != 0)
            ret = 0;
        else
            fv->type = 5;
        if (ret == 1 && (ret = GCFStruct_AppendStringListFV(fv, name) == 0) == 1) {
            switch (id) {
            case 10:
                if (dynstring_append(str, s_08149290, matcher->info[0]) != 0)
                    ret = 0;
                else if ((res = GCFStruct_AppendStringListFV(fv, *str)) != 0)
                    ret = 0;
                break;
            case 11:
                if (dynstring_append(str, s_08149290, matcher->info[1]) != 0 || GCFStruct_AppendStringListFV(fv,
                                                                                                             *str) != 0)
                    ret = 0;
                break;
            case 12:
                if (dynstring_append(str, s_08149290, matcher->info[2]) != 0)
                    ret = 0;
                else if (GCFStruct_AppendStringListFV(fv, *str) != 0)
                    ret = 0;
                break;
            case 13:
                if (dynstring_append(str, s_08149290, matcher->info[3]) != 0 || GCFStruct_AppendStringListFV(fv,
                                                                                                             *str) != 0)
                    ret = 0;
                break;
            case 14:
                value = matcher->info[4];
                if (dynstring_append(str, s_08149294, value >> 16 & 0xff, value >> 8 & 0xff,
                                     value & 0xff) != 0 || (err = GCFStruct_AppendStringListFV(fv, *str)) != 0)
                    ret = 0;
                break;
            case 15:
                value = matcher->info[5];
                if (dynstring_append(str, s_08149294, value >> 16 & 0xff, value >> 8 & 0xff,
                                     value & 0xff) != 0 || GCFStruct_AppendStringListFV(fv, *str) != 0)
                    ret = 0;
                break;
            case 16:
                value = matcher->info[6];
                if (dynstring_append(str, s_08149294, value >> 16 & 0xff, value >> 8 & 0xff,
                                     value & 0xff) != 0 || GCFStruct_AppendStringListFV(fv, *str) != 0)
                    ret = 0;
                break;
            case 17:
                value = matcher->info[7];
                if (dynstring_append(str, s_08149294, value >> 16 & 0xff, value >> 8 & 0xff,
                                     value & 0xff) != 0 || GCFStruct_AppendStringListFV(fv, *str) != 0)
                    ret = 0;
                break;
            default:
                ret = 0;
                break;
            }
            if (ret == 1) {
                err = GCFStruct_AppendListFV(list, fv);
                if (err != 0)
                    ret = 0;
            }
        }
        if (ret != 1) {
            if (fv != 0) {
                GCFStruct_FreeFV(fv);
                fv = 0;
            }
        }
    }
    if (str != 0) {
        if (dynstring_deInit(&str) != 0)
            ret = 0;
    }
    return ret;
}
