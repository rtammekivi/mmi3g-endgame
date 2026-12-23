/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    char dir[514];
    char f514[1690];
    int f2204;
    int f2208;
    int f2212;
    int f2216[269];
    int f3292;
    char f3296[549];
    char f3845[259];
    int f4104;
    char f4108[260];
    int f4368;
    int f4372;
    int f4376[66];
    char f4640[276];
    int f4916;
};

struct ModelData {
    int f0[10];
    void *f40;
    int f44;
    void *f48;
    void *f52;
    char name[4];
};

struct DsrSrec {
    int f0;
    struct ModelData *model;
    int f8[60];
    struct SrecSearch *search;
    int f252[228];
    int f1164;
    int f1168;
    int f1172;
    int f1176;
    int f1180[5];
    char *f1200;
    int f1204;
    char *f1208;
    int f1212;
    int f1216;
};

struct SrecSearch {
    int f0[1146];
    int f4584;
};

extern char s_0815ea0c[], s_0815ea2c[], s_0815ea34[], s_0815ea3c[], s_0815f518[], s_0815f5a4[], s_0815f5c8[];

char *Files_MakeFileName(const char *dir, const char *name);
void DsrParam_Lock(void) __asm__("FUN_08105284");
void DsrParam_Unlock(void) __asm__("FUN_081052a0");
int DsrF_IsBusy(int handle) __asm__("FUN_080a908c");
int Srec_FreeData(void *srec) __asm__("FUN_080b3950");
const char *Srec_GetError(void *srec) __asm__("FUN_080bffb8");
void SearchTask_Free(void *task) __asm__("FUN_080b2090");
int Srec_LoadModelFile(void *srec, const char *name, int mapped) __asm__("FUN_080b458c");
void Files_FreeName(char **name) __asm__("FUN_080aae2c");
int Srec_GetWordCount(void *srec) __asm__("FUN_080bf4e0");
int Srec_GetPhoneCount(void *srec) __asm__("FUN_080bf708");
const char *Srec_GetWordText(void *srec, int index) __asm__("FUN_080bedf0");
int DsrF_CheckLicense(void *data, char *text, int size, unsigned int kind, int speaker, void *model)
    __asm__("FUN_080aae50");
int License_GetMaxWords(void *data) __asm__("FUN_080cd378");
void Text_Invert(char *text, int size, const char *source) __asm__("FUN_080a8d7c");
int SearchTask_Create(void *a, void *b, void *task, void *c, int count, const char *(*text)(void *srec, int index), void *srec)
    __asm__("FUN_080b2224");
int DsrF_LoadData(int handle, int *nwords) __asm__("FUN_080ab304");

int DsrF_LoadData(int handle, int *nwords)
{
    char *name;
    int count;
    int code;
    int ret;

    if ((unsigned int)handle > 63 || DSR_handles[handle] == 0)
        return 1;
    DsrParam_Lock();
    {
        struct Dsr *dsr = DSR_handles[handle];
        unsigned int state = dsr->state;

        if (state == 1 || state == 5 || DsrF_IsBusy(handle)) {
            DsrF_ReportState(handle);
            DsrParam_Unlock();
            return 2;
        }
        if (state == 3 || state == 4 || state == 11 || state == 13) {
            if (Srec_FreeData(dsr->srec) != 0) {
                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f518);
                DsrParam_Unlock();
                return 21;
            }
            SearchTask_Free(DSR_handles[handle]->search);
            DSR_handles[handle]->state = 2;
        }
    }
    name = Files_MakeFileName(DSR_handles[handle]->config->dir, DSR_handles[handle]->config->f514);
    if (name == 0) {
        DsrParam_Unlock();
        return 9;
    }
    {
        struct DsrConfig *config = DSR_handles[handle]->config;
        struct DsrSrec *srec = DSR_handles[handle]->srec;

        srec->f1164 = config->f2204;
        srec->f1168 = config->f3292;
        srec->f1176 = config->f2212 / 10;
        srec->f1200 = config->f3845;
        srec->f1204 = config->f4104;
        srec->f1208 = config->f4108;
        srec->f1212 = config->f4368;
        srec->f1216 = config->f4372;
        ret = Srec_LoadModelFile(srec, name, config->f4916 != 0);
    }
    if (ret != 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f5a4);
        StarRec_PAL_strcat(DSR_handles[handle]->message, Srec_GetError(DSR_handles[handle]->srec));
        Files_FreeName(&name);
        DsrParam_Unlock();
        return ret;
    }
    ((struct DsrSrec *)DSR_handles[handle]->srec)->search->f4584 = DSR_handles[handle]->config->f2208;
    Files_FreeName(&name);
    count = Srec_GetWordCount(DSR_handles[handle]->srec);
    if (nwords != 0)
        *nwords = count;
    code = DsrF_CheckLicense((void *)DSR_handles[handle]->memory, DSR_handles[handle]->message, 513, 3, count, 0);
    if (code == 1) {
        char number[16];
        char text[64];

        Text_Invert(DSR_handles[handle]->message, 513, s_0815ea0c);
        Text_Invert(text, 64, s_0815ea3c);
        StarRec_PAL_strcat(DSR_handles[handle]->message, text);
        StarRec_PAL_strcat(DSR_handles[handle]->message, int2dezstr(License_GetMaxWords((void *)DSR_handles[handle]->memory), number));
        Text_Invert(text, 64, s_0815ea34);
        StarRec_PAL_strcat(DSR_handles[handle]->message, text);
        StarRec_PAL_strcat(DSR_handles[handle]->message, int2dezstr(count, number));
        Text_Invert(text, 64, s_0815ea2c);
        StarRec_PAL_strcat(DSR_handles[handle]->message, text);
    }
    if (code != 0) {
        Srec_FreeData(DSR_handles[handle]->srec);
        DSR_handles[handle]->state = 2;
        DsrParam_Unlock();
        return 21;
    }
    {
        struct DsrSrec *srec = DSR_handles[handle]->srec;

        if (srec->model->f48 != 0) {
            if (SearchTask_Create(srec->model->f48, srec->model->f52, DSR_handles[handle]->search, srec->model->f40,
                                  Srec_GetPhoneCount(srec), Srec_GetWordText, srec) != 0) {
                int err = Srec_FreeData(DSR_handles[handle]->srec);

                StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f5c8);
                DsrParam_Unlock();
                return err;
            }
        }
        DSR_handles[handle]->state = 3;
        StarRec_PAL_strcpy(DSR_handles[handle]->config->f4640, srec->model->name);
    }
    DsrParam_Unlock();
    return 0;
}
