/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

unsigned int StarRec_PAL_strlen(const char *text);
char *StarRec_PAL_strcpy(char *to, const char *from);
char *StarRec_PAL_strcat(char *to, const char *from);
char *StarRec_PAL_strncpy(char *to, const char *from, int size);
int DsrPhase_GetF0(int f260) __asm__("FUN_0810a1d4");
void DsrPhase_2513(int f264, int value) __asm__("FUN_0810b13c");
unsigned short Phonetizer_Start(struct Srec *srec, const char *text, int max, int single,
                                int *more) __asm__("FUN_0810a508");
unsigned short Phonetizer_Next(struct Srec *srec, char **phones, int *more) __asm__("FUN_0810a3f4");
int StarRec_MapToolError(unsigned short code) __asm__("FUN_080bca54");
void Srec_066(char *message, int size, const char *separator, const char *text) __asm__("FUN_080bc34c");
int Srec_CleanPhones(struct Srec *srec, const char *text) __asm__("FUN_080bc83c");
int Srec_AddWord(struct Srec *srec, int rule, int index, const char *name, char *text, int converted, int compact,
                 int mode, int *exists, int coding) __asm__("FUN_080bb6ac");
int Srec_CheckWord(struct Srec *srec, int rule, int index, const char *name, const char *text, char *phones, int mode,
                   int type, int *exists, int coding) __asm__("FUN_080bc3bc");

extern char s_081615f0[], s_081615fc[], s_08161600[], s_0816161c[], s_08161628[], s_0816163c[], s_0816165c[];

int Srec_CheckWord(struct Srec *srec, int rule, int index, const char *name, const char *text, char *phones, int mode,
                   int type, int *exists, int coding)
{
    int result;
    int error = 0;
    char unknown[10] = "";
    char *next = 0;
    int more = 1;
    int count = 0;
    int max = 0;

    if (!srec->parser) {
        result = -1;
        goto done;
    }
    if (phones && mode == 2) {
        result = Srec_AddWord(srec, rule, index, name, phones, srec->f1148[0], 0, mode, exists, coding);
        goto done;
    }
    if (DsrPhase_GetF0(srec->f260) > 1) {
        max = srec->f1216;
    } else {
        srec->f1120 = srec->f1120 + srec->f1216;
        max = srec->f1120 - srec->f1116;
        if (max <= 0)
            max = 1;
    }
    switch (type) {
    case 0:
        DsrPhase_2513(srec->f264, 0);
        break;
    case 1:
        DsrPhase_2513(srec->f264, 1);
        break;
    }
    result = StarRec_MapToolError(Phonetizer_Start(srec, text, max, mode == 1, &more));
    if (result) {
        Srec_066(srec->message, 257, s_081615fc, name);
        goto done;
    }
    while (more) {
        srec->f1116 = srec->f1116 + 1;
        result = StarRec_MapToolError(Phonetizer_Next(srec, &next, &more));
        if (result) {
            Srec_066(srec->message, 257, s_081615fc, name);
            goto done;
        }
        if ((mode == 2 && !srec->f1212) || !mode) {
            if (*(unsigned char *)next) {
                result = Srec_AddWord(srec, rule, index, name, next, 0, 1, mode, exists, coding);
                if (!result) {
                    count++;
                } else if (result == -14) {
                } else if (result == -11) {
                    error = result;
                    StarRec_PAL_strncpy(unknown, srec->message, 9);
                } else {
                    StarRec_PAL_strncpy(srec->message, s_08161600, 257);
                    Srec_066(srec->message, 257, s_081615fc, name);
                    goto done;
                }
            }
            if (!mode)
                goto done;
        } else {
            if (mode == 1)
                result = Srec_CleanPhones(srec, next);
            goto done;
        }
    }
    if (error) {
        if (result == -11) {
            StarRec_PAL_strcpy(srec->message, s_0816161c);
            StarRec_PAL_strcat(srec->message, unknown);
            StarRec_PAL_strcat(srec->message, s_08161628);
        }
        result = error;
    } else if (count > 0) {
        result = 0;
    } else {
        result = -14;
        StarRec_PAL_strcpy(srec->message, s_0816163c);
        Srec_066(srec->message, 257, name ? name : s_081615f0, s_0816165c);
    }
done:
    return result;
}
