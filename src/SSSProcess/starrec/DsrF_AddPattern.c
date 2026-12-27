/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[464];
    int f1856;
    int f1860;
    int f1864;
    int f1868[4];
    int model;
    int modelType;
    int modelValue;
    int f1896[82];
    int f2224;
    int f2228[332];
    char phoneticCode[32];
    char ignored[1];
};

struct DsrSrec {
    int f0[287];
    int f1148;
    int f1152;
    int f1156;
    int f1160;
};

extern char s_0815e9dc[], s_0815e9e8[], s_0815e9f8[], s_0815ea04[], s_0815ea78[], s_0815f680[], s_081604c0[];
extern char s_081606f4[], s_08160740[], s_081607ac[], s_081607cc[], s_08160800[], s_0816083c[];
extern char s_08160864[], s_08160880[], s_081608a0[], s_081608c0[], s_081608fc[], s_0816091c[], s_08160940[];
extern char s_08160988[], s_081609b8[];

void *internStarRec_PAL_calloc(int count, int size);
char *StarRec_PAL_strncpy(char *dest, const char *src, unsigned int size);
char *StarRec_PAL_strncat(char *dest, const char *src, unsigned int size);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size);
char *StarRec_PAL_strchr(const char *s, int c);
char *StarRec_PAL_strstr(const char *s, const char *sub);
unsigned int StarRec_PAL_strspn(const char *s, const char *set);
unsigned int StarRec_PAL_strcspn(const char *s, const char *set);

const char *Srec_GetErrorText(void *srec) __asm__("FUN_080bffb8");
void Srec_EnterPhase(void *srec, int phase) __asm__("FUN_080c120c");
void Srec_LeavePhase(void *srec, int phase) __asm__("FUN_080c1248");
int Srec_CheckWord(void *srec, int rule, int index, const char *name, const char *text, const char *phones, int mode,
                   int type, int *exists, int coding) __asm__("FUN_080bc3bc");
int DsrF_AddPattern(int handle, int number, const char *name, const char *phones) __asm__("FUN_080afb14");

static inline char *DsrF_RemoveIgnored(const char *text, const char *ignored)
{
    char *result = internStarRec_PAL_calloc(StarRec_PAL_strlen(text) + 2, 1);
    char *out = result;

    if (result != 0) {
        while (*text != 0) {
            char code[8] = {0};
            unsigned int size = 0;
            char space[] = " \t";
            unsigned int skip = 0;
            unsigned int count = StarRec_PAL_strspn(text, space);
            unsigned int i;

            if (count == 0) {
                for (i = 0; i <= 6; i++) {
                    code[i] = text[i];
                    if (text[i] >= 0 || text[i + 1] >= 0 || ((unsigned char)text[i + 1] & 0xc0) == 0xc0) {
                        size = i + 1;
                        code[i + 1] = 0;
                        break;
                    }
                }
            }
            if (count == 0 && size != 0) {
                const char *list = ignored;

                while (list != 0 && StarRec_PAL_strlen(list) != 0) {
                    int step;
                    const char *found = StarRec_PAL_strstr(list, code);

                    if (found != 0) {
                        unsigned int length = 0;

                        if (found == list || StarRec_PAL_strchr(space, (unsigned char)found[-1]) != 0)
                            length = StarRec_PAL_strcspn(found, space);
                        if (length != 0) {
                            if (StarRec_PAL_strncmp(text, found, length) == 0 && length > skip)
                                skip = length;
                            found += length;
                        }
                        if (*found)
                            step = 1;
                        else
                            step = 0;
                        found += step;
                    }
                    list = found;
                }
                if (skip == 0)
                    count = size;
            }
            if (count != 0) {
                StarRec_PAL_strncpy(out, text, count);
                text += count;
                out += count;
            } else {
                text += skip;
            }
        }
        StarRec_PAL_strcpy(out, s_0815ea78);
    }
    return result;
}

int DsrF_AddPattern(int handle, int number, const char *text, const char *phones)
{
    struct DsrSrec *srec;
    int rule;
    int err = 0;
    int allocated = 0;
    int coding;
    const char *name = text;
    int exists;
    int type;
    int ret = DsrF_CheckState(handle, 15, DSR_END_STATES);

    if (ret != 0)
        return ret;
    rule = DSR_handles[handle]->config->model;
    type = DSR_handles[handle]->config->modelType;
    if (rule < 0 || (type != 7 && type != 11)) {
        DsrF_ReportState(handle);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 2;
    }
    srec = DSR_handles[handle]->srec;
    srec->f1148 = DSR_handles[handle]->config->f2224;
    srec->f1152 = DSR_handles[handle]->config->f1856;
    srec->f1156 = DSR_handles[handle]->config->f1860;
    srec->f1160 = DSR_handles[handle]->config->f1864;
    if (phones == 0 || StarRec_PAL_strcmp(DSR_handles[handle]->config->phoneticCode, s_0815ea04) == 0) {
        coding = 0;
    } else if (StarRec_PAL_strcmp(DSR_handles[handle]->config->phoneticCode, s_0815e9f8) == 0) {
        coding = 1;
    } else if (StarRec_PAL_strcmp(DSR_handles[handle]->config->phoneticCode, s_0815e9e8) == 0) {
        coding = 2;
    } else if (StarRec_PAL_strcmp(DSR_handles[handle]->config->phoneticCode, s_0815e9dc) == 0) {
        coding = 0;
        if (StarRec_PAL_strlen(DSR_handles[handle]->config->ignored) != 0) {
            allocated = 1;
            text = DsrF_RemoveIgnored(phones, DSR_handles[handle]->config->ignored);
            if (text == 0)
                err = 9;
        } else {
            text = phones;
        }
        phones = 0;
        phones = 0;
    } else {
        coding = 0;
        err = 5;
    }
    if (err == 0) {
        Srec_EnterPhase(srec, 15);
        err = Srec_CheckWord(srec, rule, number, name, text, phones, 2, DSR_handles[handle]->mode, &exists, coding);
        Srec_LeavePhase(srec, 15);
    }
    switch (err) {
    case 0:
        break;
    case -1:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081606f4);
        int2dezstr(number, DSR_handles[handle]->message + StarRec_PAL_strlen(DSR_handles[handle]->message));
        ret = 50;
        break;
    case -2:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160740);
        ret = 60;
        break;
    case -3:
    case 9:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f680);
        ret = 9;
        break;
    case -4:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081607ac);
        ret = 51;
        break;
    case -5:
    case -6:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081607cc);
        ret = 61;
        break;
    case -7:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160800);
        ret = 56;
        break;
    case -8:
    case -14:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0816083c);
        StarRec_PAL_strncat(DSR_handles[handle]->message, Srec_GetErrorText(srec),
                            512 - StarRec_PAL_strlen(DSR_handles[handle]->message));
        DSR_handles[handle]->message[512] = 0;
        ret = 66;
        break;
    case -1000:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160864);
        StarRec_PAL_strncat(DSR_handles[handle]->message, Srec_GetErrorText(srec),
                            512 - StarRec_PAL_strlen(DSR_handles[handle]->message));
        DSR_handles[handle]->message[512] = 0;
        ret = 21;
        break;
    case -9:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160880);
        ret = 21;
        break;
    case -10:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081608a0);
        ret = 61;
        break;
    case -16:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081608c0);
        ret = 61;
        break;
    case -11:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081608fc);
        StarRec_PAL_strncat(DSR_handles[handle]->message, Srec_GetErrorText(srec),
                            512 - StarRec_PAL_strlen(DSR_handles[handle]->message));
        DSR_handles[handle]->message[512] = 0;
        ret = 61;
        break;
    case -12:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0816091c);
        ret = 5;
        break;
    case -13:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160940);
        ret = 70;
        break;
    case -15:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_08160988);
        ret = 5;
        break;
    case 5:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081609b8);
        ret = 5;
        break;
    default:
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081604c0);
        StarRec_PAL_strncat(DSR_handles[handle]->message, Srec_GetErrorText(srec),
                            512 - StarRec_PAL_strlen(DSR_handles[handle]->message));
        DSR_handles[handle]->message[512] = 0;
        ret = 21;
        break;
    }
    if (allocated != 0)
        internStarRec_PAL_free((char *)text);
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return ret;
}
