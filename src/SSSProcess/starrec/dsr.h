#ifndef STARREC_DSR_H
#define STARREC_DSR_H

#define DSR_ANY_STATE (-8439)
#define DSR_END_STATES (-4435)

struct Dsr {
    unsigned int state;
    char message[516];
    int memory;
    struct DsrConfig *config;
    void *srec;
    int f532;
    void *param;
    int f540[130];
    void *search;
    int f1064;
    struct DsrMutex *mutex;
    int f1072[66];
    void *f1336;
    int lastState;
    int mode;
};

struct DsrSwitch {
    int valid;
    int value;
};

struct Search {
    int f0[27];
    int error;
};

struct SearchTask {
    int f0[2];
    struct Search *search;
    void *buffer;
    void *records;
    int f20[703];
    int pending;
};

extern struct Dsr *DSR_handles[] __asm__("d_081806c8");

int DsrF_CheckState(int handle, int state, ...) __asm__("FUN_080a8f5c");
void DsrF_ReportState(int handle) __asm__("FUN_080a8e68");
void DsrParam_MutexSignal(void *mutex) __asm__("FUN_08105300");
void DsrParam_MutexWait(void *mutex) __asm__("FUN_081052ec");
char *StarRec_PAL_strcpy(char *dest, const char *src);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcat(char *dest, const char *src);
int int2dezstr(int value, char *dest);
void internStarRec_PAL_free(void *p);

#endif
