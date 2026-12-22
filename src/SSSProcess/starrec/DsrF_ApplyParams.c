/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    char f0[1060];
    unsigned int f1060;
    char f1064[808];
    int f1872;
    char f1876[1420];
    char f3296[1080];
    char f4376[260];
    int f4636;
    char f4640[268];
    unsigned int f4908;
};

struct DsrEngine {
    int f0[46];
    void *f184;
    int f188[2];
    void *f196;
};

struct DsrState {
    int f0[131];
    struct DsrConfig *config;
    struct DsrEngine *srec;
    int f532[203];
    int wildcard;
};

extern char s_0815f158[], s_0815f15c[];

char *StarRec_PAL_strstr(const char *text, const char *part);
int sseReset(void *data);
void PreFilter_Reset(void *filter) __asm__("FUN_0810d060");
void DsrF_ReportParam(int handle, int param, const char *text) __asm__("FUN_080a9100");
void Srec_SetF1872(struct DsrEngine *srec, int value) __asm__("FUN_080c0200");
void Srec_SetF1060(struct DsrEngine *srec, unsigned int value) __asm__("FUN_080c01b8");
void Srec_SetF4908(struct DsrEngine *srec, unsigned int value) __asm__("FUN_080c032c");
int DsrF_ApplyParams(int handle) __asm__("FUN_080a98b4");

int DsrF_ApplyParams(int handle)
{
    struct DsrState *dsr = (struct DsrState *)DSR_handles[handle];
    int beam = dsr->config->f1872;
    unsigned int mode = dsr->config->f1060;
    unsigned int level = dsr->config->f4908;
    int error = 0;

    if (beam != 0 && beam <= 9)
        error = 263;
    if (mode > 9)
        error = 268;
    if (level > 2)
        error = 296;
    if (error == 0) {
        Srec_SetF1872(dsr->srec, beam);
        Srec_SetF1060(dsr->srec, mode);
        Srec_SetF4908(dsr->srec, level);
        if (dsr->config->f4636 != 0) {
            if (dsr->srec->f184 != 0 || dsr->srec->f196 != 0) {
                sseReset(dsr->srec->f184);
                PreFilter_Reset(dsr->srec->f196);
            }
            dsr->config->f4636 = 0;
        }
        if (StarRec_PAL_strstr(dsr->config->f4376, s_0815f158) != 0
            || (StarRec_PAL_strlen(dsr->config->f3296) != 0
                && StarRec_PAL_strstr(dsr->config->f4376, dsr->config->f3296) != 0))
            dsr->wildcard = 1;
        else
            dsr->wildcard = 0;
        return 0;
    }
    DsrF_ReportParam(handle, error, s_0815f15c);
    return 5;
}
