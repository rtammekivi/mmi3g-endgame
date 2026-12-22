struct GCFStruct {
    int type;
};

struct EncoderConfig {
    const char *name;
    void *ops;
    void *param;
};

struct SSDsrEnrollConfig {
    const char *svcName;
    void *f4;
    const char *patternListName;
    void *f12[2];
    const char *callname;
    struct EncoderConfig *encoders;
};

struct SSDsrEnroll {
    void *cdispatcher;
    void *f4;
    struct SSDsrEnrollConfig *config;
    void *patternList;
    void *dsr;
    char *enrollRule;
    char *patternname;
    char *extension;
    char *lastPattern;
    void *source;
    int f40;
    int number;
    char *rulename;
    int f52;
    struct GCFStruct *f56;
    struct GCFStruct *f60;
    struct GCFStruct *f64;
    struct GCFStruct *f68;
    void *f72;
    void *f76;
    void *f80;
    void *mutex;
    void *sema;
    int f92[4];
    int f108;
    int *ignoredErrors;
    unsigned int numIgnoredErrors;
    int f120;
    void *f124;
};

int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
int CDispatcher_SendInfo2Router(void *cdispatcher, const char *msg);
int CDispatcher_SendGCFStruct2Router(void *cdispatcher, struct GCFStruct *gcf);
int GCFStruct_CreateRespHeader(struct GCFStruct *req, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *name, const char **value);
int GCFStruct_AppendIntFV(struct GCFStruct *gcf, const char *name, int value);
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *name, const char *value);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendIntListFV(void *fv, int value);
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *fv);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
int SSDsr_SetErrorMsg(void *dsr, const char *prefix, const char *msg) __asm__("FUN_080e6480");
void *SSDsr_GetF12(void *dsr) __asm__("FUN_080e6468");
const char *DSR_GetErrorText(void *handle) __asm__("FUN_080aee48");
int DSR_GetParam(void *handle, int id, ...) __asm__("FUN_080aacb0");
int SSDsrEnroll_StorePattern(struct SSDsrEnroll *enroll, int number, const char *rulename) __asm__("FUN_080655f4");
const char *GetPatternNrList(struct SSDsrEnroll *enroll, const char *rulename, int *count, int **list)
    __asm__("FUN_08065f90");
