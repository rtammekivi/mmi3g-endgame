/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

#include <stdarg.h>

extern char s_0815ea54[], s_0815ea68[], s_0815ea6c[], s_0815f19c[], s_0815f1b4[], s_0815f1d8[], s_0815f1fc[];
extern char s_0815f20c[], s_0815f220[], s_0815f230[], s_0815f248[], s_0815f268[], s_0815f280[], s_0815f294[];
extern const char s_0815f2bc[];
extern char s_0815f3c8[], s_0815f3dc[];

struct Srec {
    int f0[177];
    void *files[3];
};

void *memset(void *p, int c, unsigned int size);
char *uint2hexstr(unsigned int value, char *dest);
int DsrParam_GetType(void *param, int no) __asm__("FUN_08105208");
void *Rps_GetValue(void *param, int no) __asm__("FUN_081045e4");
int Rps_SetText(void *param, int no, const char *text) __asm__("FUN_08104608");
int DsrParam_IsIndex(int index) __asm__("FUN_080a9b38");
int Srec_OpenFile(struct Srec *srec, const char *name, void **file) __asm__("FUN_080b33a8");
int Srec_GetSubsetMax(struct Srec *srec) __asm__("FUN_080bf6dc");
int Srec_Restart(struct Srec *srec) __asm__("FUN_080c1284");
void DsrF_ReportParam(int handle, int param, const char *text) __asm__("FUN_080a9100");
int DsrF_ApplyParams(int handle) __asm__("FUN_080a98b4");
int DsrParam_SetInt(int value, int min, int max, void *dst, unsigned int size, int handle, int no) __asm__("FUN_080a9ad8");
int DsrParam_ParseValues(int handle, unsigned int no, ...) __asm__("FUN_080aa10c");
int DsrParam_ParseValuesV(int handle, unsigned int no, va_list args) __asm__("FUN_080a9b4c");

static __inline__ void clearText(char *text, int size)
{
    text[0] = s_0815f2bc[0];
    memset(text + 1, 0, size - 1);
}

int DsrParam_ParseValuesV(int handle, unsigned int no, va_list args)
    {
    int ret = 0;
    void *param = DSR_handles[handle]->param;
    struct Srec *srec = DSR_handles[handle]->srec;
    int type = DsrParam_GetType(param, no);
    void *value = Rps_GetValue(param, no);
    int inverted = 0;
    void *dst = value;

    for (;;) {
        if (type < 0) {
            ret = 5;
            DsrF_ReportParam(handle, no, s_0815f19c);
        } else if (((unsigned int)type >> 29) & 1) {
            ret = 5;
            DsrF_ReportParam(handle, no, s_0815f1b4);
        } else if ((type & 255) != 0 && dst == 0) {
            ret = 5;
            DsrF_ReportParam(handle, no, s_0815f1d8);
        } else {
            switch (type & 255) {
            case 0:
                break;
            case 1: {
                char *text = va_arg(args, char *);
                const char *error = 0;

                if (text != 0) {
                    if (text != dst) {
                        if (StarRec_PAL_strlen(text) <= 256u)
                            StarRec_PAL_strcpy(dst, text);
                        else
                            error = s_0815f1fc;
                    }
                } else {
                    error = s_0815f20c;
                }
                if (error != 0) {
                    ret = 5;
                    DsrF_ReportParam(handle, no, error);
                }
                break;
            }
            case 7: {
                char *text = va_arg(args, char *);
                const char *error = 0;

                if (text != 0) {
                    int err = Rps_SetText(param, no, text);

                    if (err != 0)
                        error = err == -5 ? s_0815f220 : s_0815f230;
                } else {
                    error = s_0815f20c;
                }
                if (error != 0) {
                    ret = 5;
                    DsrF_ReportParam(handle, no, error);
                }
                break;
            }
            case 2:
            case 3:
                ret = DsrParam_SetInt(va_arg(args, int), -2147483647, 2147483647, dst, 4, handle, no);
                break;
            case 5:
                ret = DsrParam_SetInt(va_arg(args, int), -128, 127, dst, 1, handle, no);
                break;
            case 6:
                ret = DsrParam_SetInt(va_arg(args, int), -32768, 32767, dst, 2, handle, no);
                break;
            case 8:
                inverted = 1;
            case 4: {
                int value = va_arg(args, int) != 0;

                if (inverted != 0 && value != 0) {
                    ret = 5;
                    DsrF_ReportParam(handle, no, s_0815f248);
                } else {
                    *(int *)dst = value;
                }
                break;
            }
            default:
                ret = 5;
                DsrF_ReportParam(handle, no, s_0815f268);
                break;
            }
            if (ret == 0) {
                switch (no) {
                case 1024:
                    if (Srec_Restart(srec) != 0)
                        ret = 2000;
                    break;
                case 277: {
                    int index = *(int *)dst;
                    char *text = va_arg(args, char *);

                    if (DsrParam_IsIndex(index)) {
                        ret = DsrParam_ParseValues(handle, index + 8193, text);
                    } else {
                        DsrF_ReportParam(handle, no, s_0815ea54);
                        ret = 5;
                    }
                    break;
                }
                case 260:
                    switch (*(int *)dst) {
                    case 0:
                        ret = DsrParam_ParseValues(handle, 259, s_0815ea68);
                        break;
                    case 2:
                        ret = DsrParam_ParseValues(handle, 259, s_0815ea6c);
                        break;
                    default:
                        ret = 5;
                        DsrF_ReportParam(handle, no, s_0815f280);
                        break;
                    }
                    break;
                case 262: {
                    const char *error = 0;
                    int count = va_arg(args, int);

                    ret = 0;
                    if (count <= 0) {
                        error = s_0815f294;
                    } else {
                        int max = Srec_GetSubsetMax(srec);
                        char text[267];
                        char *pos;
                        int *list;
                        int value;

                        clearText(text, sizeof(text));
                        pos = text + StarRec_PAL_strlen(text);
                        list = va_arg(args, int *);
                        if (list == 0)
                            error = s_0815f20c;
                        while (count > 0 && list != 0) {
                            value = -1;
                            ret = DsrParam_SetInt(*list, 0, max, &value, 4, handle, no);
                            if (ret != 0)
                                break;
                            uint2hexstr(value, pos);
                            if (count > 1) {
                                StarRec_PAL_strcat(pos, s_0815f3dc);
                                if ((unsigned int)(pos - text) > 256) {
                                    error = s_0815f3c8;
                                    break;
                                }
                            }
                            count--;
                            list++;
                            pos += StarRec_PAL_strlen(pos);
                        }
                        if (ret == 0 && error == 0)
                            ret = DsrParam_ParseValues(handle, 261, text);
                    }
                    if (error != 0) {
                        ret = 5;
                        DsrF_ReportParam(handle, no, error);
                    }
                    break;
                }
                default: {
                    void **file = 0;

                    if (no == 273)
                        file = &srec->files[0];
                    else if (no == 274)
                        file = &srec->files[1];
                    else if (no == 275)
                        file = &srec->files[2];
                    if (file != 0) {
                        if (Srec_OpenFile(srec, dst, file) != 0)
                            ret = 5;
                    }
                    break;
                }
                }
                if (ret == 0)
                    ret = DsrF_ApplyParams(handle);
            }
        }
        break;
    }
    return ret;
}
