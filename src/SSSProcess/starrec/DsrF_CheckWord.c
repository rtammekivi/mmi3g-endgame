/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[464];
    int f1856;
    int f1860;
    int f1864;
    int f1868;
    int f1872[88];
    int f2224;
};

struct DsrRules {
    int f0[13];
    int first;
};

struct DsrLexicon {
    int f0[10];
    struct DsrRules *rules;
};

struct DsrSrec {
    int f0[62];
    struct DsrLexicon *lexicon;
    int f252[212];
    char *transcription;
    int f1104[11];
    int f1148;
    int f1152;
    int f1156;
    int f1160;
};

extern char s_081603f0[], s_08160528[], s_081607cc[], s_08160e8c[], s_08160eb8[], s_08160eec[];
extern char s_08160f04[], s_08160f34[], s_08160f54[], s_08160f7c[];

int Srec_FindModel(void *srec, const char *name, int *index) __asm__("FUN_080b5cc4");
int Srec_StartNet(void *srec, int kind, int index, int value) __asm__("FUN_080bb2fc");
void Srec_StopNet(void *srec) __asm__("FUN_080bb1f4");
const char *Srec_GetError(void *srec) __asm__("FUN_080bffb8");
int Srec_CheckWord(void *srec, int rule, int index, const char *name, const char *text, char *phones, int mode, int type, int *exists, int coding) __asm__("FUN_080bc3bc");
int DsrF_CheckWord(unsigned int handle, const char *word, const char *rulename, char *transcription, int *exists) __asm__("FUN_080b1df8");

int DsrF_CheckWord(unsigned int handle, const char *word, const char *rulename, char *transcription, int *exists)
{
    int index;
    int dummy;
    struct Dsr *dsr;
    struct DsrSrec *srec;
    int type;
    int err;
    int ret;

    if (handle > 63 || DSR_handles[handle] == 0) {
        ret = 1;
        goto done;
    }
    dsr = DSR_handles[handle];
    DsrParam_MutexWait(dsr->mutex);
    if (dsr->state != 4) {
        ret = 2;
        DsrF_ReportState(handle);
    } else {
        ret = 0;
        srec = DSR_handles[handle]->srec;
        index = srec->lexicon->rules->first;
        srec->f1148 = dsr->config->f2224;
        srec->f1152 = dsr->config->f1856;
        srec->f1156 = dsr->config->f1860;
        srec->f1160 = dsr->config->f1864;
        if (rulename != 0) {
            type = Srec_FindModel(srec, rulename, &index);
            if (type < 0) {
                StarRec_PAL_strcpy(dsr->message, s_081603f0);
                StarRec_PAL_strcat(dsr->message, rulename);
                ret = 50;
            } else if (type != 7 && type != 11) {
                StarRec_PAL_strcpy(dsr->message, s_08160e8c);
                StarRec_PAL_strcat(dsr->message, rulename);
                ret = 50;
            }
        }
        *exists = 0;
        if (ret == 0) {
            err = Srec_StartNet(srec, 1, index, 0);
            if (err == 0)
                err = Srec_CheckWord(srec, index, 0, word, word, 0, 0, dsr->mode, exists, 0);
            if (err == 0)
                err = Srec_CheckWord(srec, index, 0, word, word, 0, 1, dsr->mode, &dummy, 0);
            Srec_StopNet(srec);
            if (err == 0) {
                StarRec_PAL_strcpy(transcription, srec->transcription);
            } else if (err == -2) {
                StarRec_PAL_strcpy(dsr->message, s_08160eb8);
                ret = 60;
            } else if (err == -5 || err == -6) {
                StarRec_PAL_strcpy(dsr->message, s_081607cc);
                ret = 61;
            } else if (err == -7) {
                StarRec_PAL_strcpy(dsr->message, s_08160eec);
                ret = 56;
            } else if (err == -10) {
                StarRec_PAL_strcpy(dsr->message, s_08160f04);
                ret = 61;
            } else if (err == -12) {
                StarRec_PAL_strcpy(dsr->message, s_08160f34);
                ret = 5;
            } else if (err == -14) {
                StarRec_PAL_strcpy(dsr->message, s_08160f54);
                ret = 66;
            } else if (err == -99) {
                StarRec_PAL_strcpy(dsr->message, s_08160528);
                ret = 9;
            } else {
                StarRec_PAL_strcpy(dsr->message, s_08160f7c);
                StarRec_PAL_strcat(dsr->message, Srec_GetError(srec));
                ret = 21;
            }
        }
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);

done:
    return ret;
}
