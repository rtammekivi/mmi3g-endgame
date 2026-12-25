/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    char dir[257];
    char f257[2487];
    char f2744[2];
};

struct DsrParams {
    char f0[1072];
    int f1072;
    char f1076[1156];
    char noise[514];
    char f2746[257];
    char f3003[293];
    char language[1344];
    char f4640[276];
    int f4916;
};

extern char s_0815ea78[], s_0815f500[], s_0815f518[], s_0815f548[], s_0815f588[], s_08161050[], s_0816106c[];
extern unsigned int d_08161070[];
extern int d_08180fd0;

char *Files_MakeFileName(const char *dir, const char *name);
void DsrParam_Lock(void) __asm__("FUN_08105284");
void DsrParam_Unlock(void) __asm__("FUN_081052a0");
int DsrF_IsBusy(int handle) __asm__("FUN_080a908c");
int StarRecSession_IsClosed(void *session) __asm__("FUN_080a90e6");
void StarRecSession_Close(void *session) __asm__("FUN_080a90d0");
int Srec_FreeData(void *srec) __asm__("FUN_080b3950");
void Srec_FreeParams(void *srec) __asm__("FUN_080b3718");
int Srec_LoadParams(void *srec, const char *name, int mapped, int mode) __asm__("FUN_080b3abc");
const char *Srec_GetError(void *srec) __asm__("FUN_080bffb8");
int Srec_GetF1072(void *srec) __asm__("FUN_080bf778");
const char **Srec_GetLanguage(void *srec) __asm__("FUN_080bf79c");
void SearchTask_Free(void *task) __asm__("FUN_080b2090");
void Files_FreeName(char **name) __asm__("FUN_080aae2c");
int DsrF_CheckLicense(void *data, char *text, int size, unsigned int kind, int speaker, void *model)
    __asm__("FUN_080aae50");
int License_Create(void *data, void **license) __asm__("FUN_080cd2ec");
int License_Load(void *license, const char *name) __asm__("FUN_080cd332");
void Text_JoinInverted(char *text, int size, ...) __asm__("FUN_080a8da0");
struct DsrSwitch DsrParam_ParseSwitch(const char *text) __asm__("FUN_080aa3c4");
int DsrF_ApplyParams(int handle) __asm__("FUN_080a98b4");
int DsrF_LoadRecogParams(int handle) __asm__("FUN_080aaf0c");

static inline int DsrF_LoadLicense(void **license, char *name, char *current, char *message, int size, void *data)
{
    int ret = 21;
    int err = 0;
    unsigned int i;

    if (*license == 0)
        err = License_Create(data, license);
    if (err == 0) {
        if (StarRec_PAL_strcmp(name, current) != 0) {
            if (name == 0) {
                err = 2;
            } else if (StarRec_PAL_strlen(name) == 0) {
                err = 4;
            } else {
                StarRec_PAL_strcpy(current, name);
                err = License_Load(*license, name);
            }
        }
    }
    if (err == 0) {
        StarRec_PAL_strcpy(current, name);
    } else if (err == 2) {
        StarRec_PAL_strcpy(message, s_0815f500);
        ret = 9;
    } else {
        Text_JoinInverted(message, size, s_08161050, 0);
        StarRec_PAL_strcat(message, name);
        Text_JoinInverted(message + StarRec_PAL_strlen(message), size - StarRec_PAL_strlen(message), s_0816106c, 0);
        ret = 21;
    }
    if (err == 0) {
        ret = 0;
        for (i = 0; i < 2; i++)
            if (DsrF_CheckLicense(*license, message, size, d_08161070[i], 0, data) != 0)
                ret = 21;
    }
    return ret;
}

int DsrF_LoadRecogParams(int handle)
{
    int ret;
    char *name;

    if ((unsigned int)handle > 63 || DSR_handles[handle] == 0)
        return 1;
    DsrParam_Lock();
    {
        struct Dsr *dsr = DSR_handles[handle];
        unsigned int state = dsr->state;

        if (state == 5 || DsrF_IsBusy(handle) || state == 15) {
            DsrF_ReportState(handle);
            DsrParam_Unlock();
            return 2;
        }
        if (StarRecSession_IsClosed(dsr)) {
            dsr->state = dsr->lastState;
            StarRecSession_Close(dsr);
        }
    }
    ret = DsrF_LoadLicense((void **)&DSR_handles[handle]->memory, (char *)DSR_handles[handle]->config + 2746,
                           (char *)DSR_handles[handle]->config + 3003, DSR_handles[handle]->message, 513, &d_08180fd0);
    if (ret == 0) {
        if (DSR_handles[handle]->state == 4 || DSR_handles[handle]->state == 11 || DSR_handles[handle]->state == 13)
            DSR_handles[handle]->state = 3;
        StarRec_PAL_strcpy(((struct DsrParams *)DSR_handles[handle]->config)->f4640, s_0815ea78);
        if (DSR_handles[handle]->state == 3) {
            if (Srec_FreeData(DSR_handles[handle]->srec) != 0) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f518);
                DsrParam_Unlock();
                return 21;
            }
            SearchTask_Free(DSR_handles[handle]->search);
            DSR_handles[handle]->state = 2;
        }
        if (DSR_handles[handle]->state == 2) {
            Srec_FreeParams(DSR_handles[handle]->srec);
            DSR_handles[handle]->state = 1;
        }
        name = Files_MakeFileName(DSR_handles[handle]->config->dir, DSR_handles[handle]->config->f257);
        if (name == 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f548);
            ret = 9;
        }
        if (ret == 0) {
            if (DsrParam_ParseSwitch(((struct DsrParams *)DSR_handles[handle]->config)->noise).valid == 0) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f548);
                ret = 21;
            }
        }
        if (ret == 0) {
            ret = Srec_LoadParams(DSR_handles[handle]->srec, name, ((struct DsrParams *)DSR_handles[handle]->config)->f4916 != 0,
                                  DsrParam_ParseSwitch(((struct DsrParams *)DSR_handles[handle]->config)->noise).value);
            if (ret != 0) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f588);
                StarRec_PAL_strcat(DSR_handles[handle]->message, Srec_GetError(DSR_handles[handle]->srec));
            }
        }
        Files_FreeName(&name);
        if (ret == 0) {
            const char **language;

            ((struct DsrParams *)DSR_handles[handle]->config)->f1072 = Srec_GetF1072(DSR_handles[handle]->srec);
            language = Srec_GetLanguage(DSR_handles[handle]->srec);
            StarRec_PAL_strcpy(((struct DsrParams *)DSR_handles[handle]->config)->language,
                               language != 0 && *language != 0 ? *language : s_0815ea78);
            ret = DsrF_ApplyParams(handle);
            if (ret != 0)
                ret = 21;
            DSR_handles[handle]->state = 2;
            if (ret != 0) {
                Srec_FreeParams(DSR_handles[handle]->srec);
                DSR_handles[handle]->state = 1;
            }
        }
    }
    DsrParam_Unlock();
    return ret;
}
