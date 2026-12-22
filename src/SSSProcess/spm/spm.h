#ifndef SPM_H
#define SPM_H

struct GCFStruct {
    int type;
    int f4;
    int id;
    void *from;
    void *to;
};

struct SPMCallbacks {
    void *f0;
    void **compare;
};

struct SPM {
    void *cdispatcher;
    struct SPMCallbacks *callbacks;
    void *matcher;
    void *converter;
    void *confMatrix;
    char *confMatrixPath;
    void *lists;
    int tracing;
    void *traceMutex;
    void *tracer;
    int maxRecogResults;
    char **text;
};

int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
int CDispatcher_SendInfo2Router(void *cdispatcher, const char *msg);
int GCFStruct_Init(struct GCFStruct **gcf);
int GCFStruct_AddGCFAddr(void **addr, void *name);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *name, const char **value);
int CDispatcher_SendMsg2Router(void *cdispatcher, void *msg);
int CDispatcher_GetSvcConfig(void *cdispatcher, const char *service, const char *key, void *config);
char *Files_MakeFileName(const char *dir, const char *name);
char *StarRec_PAL_strchr(const char *s, int c);
void *StarRec_PAL_fopen(const char *name, const char *mode);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_remove(const char *name);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
int BuildAndSendSimpleResp(void *cdispatcher, int status, struct GCFStruct *msg) __asm__("FUN_08071190");
int SPMConvert_GetState(void *converter) __asm__("FUN_080758c0");
int SPMConvert_GetError(void *converter) __asm__("FUN_08077f08");
int SPMCheck_GetState(void *matcher) __asm__("FUN_08078e68");
int SPMCheck_GetError(void *matcher) __asm__("FUN_080808fc");

#endif
