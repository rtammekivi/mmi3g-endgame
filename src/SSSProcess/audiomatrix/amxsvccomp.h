#ifndef AMXSVCCOMP_H
#define AMXSVCCOMP_H

struct GCFListFV;

struct GCFStruct {
    int type;
    char f4[20];
    struct GCFListFV *values;
};

struct AmxModeName {
    char *name;
    struct AmxModeName *next;
};

struct AmxMultiMode {
    char *name;
    struct AmxModeName *modes;
    int f8;
    struct AmxMultiMode *next;
};

struct AmxLink {
    char *input;
    char *output;
    struct AmxLink *next;
};

struct AmxModeData {
    char *name;
    struct AmxLink *links;
    int f8[5];
    struct AmxModeData *next;
};

typedef void (*AmxTraceFn)(const char *mod, unsigned int a, const char *tag, unsigned int n, const char *what,
                           const char *name, const void *data);

struct AmxModule {
    const char *name;
    void *f4[2];
    AmxTraceFn trace;
};

struct AmxSvcComp {
    void *matrix;
    void *cdispatcher;
    struct AmxModule *module;
    const char *mode;
    struct AmxModeData *modeData;
    struct AmxMultiMode *multiModes;
    void *mutex;
};

int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
int CDispatcher_SendGCFStruct2Router(void *cdispatcher, struct GCFStruct *gcf);
void CDC_ThrowMsg(void *cdispatcher, const char *msg, const char *file, int line, int level, int type);
int GCFStruct_CreateRespHeader(struct GCFStruct *req, struct GCFStruct **resp);
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *name, const char *value);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *name, const char **value);
int GCFStruct_GetIdentifier(struct GCFStruct *gcf, const char *name, const char **value);
int GCFStruct_GetFVInteger(struct GCFListFV *fv, const char *name, const int **value);
int GCFStruct_GetNextFV4Name(struct GCFListFV *fv, const char *name, struct GCFListFV **out);
int GCFStruct_InitListFV(struct GCFListFV **fv, const char *name);
int GCFStruct_AppendStringListFV(struct GCFListFV *fv, const char *str);
int GCFStruct_AppendListFV(struct GCFListFV *list, struct GCFListFV *fv);
int GCFStruct_AppendFV(struct GCFStruct *gcf, struct GCFListFV *fv);
int GCFStruct_FreeFV(struct GCFListFV *fv);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_MutexWait(void *mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
void sAmxSvcComp_FreeLinks(struct AmxLink **links) __asm__("FUN_0806d7c0");
void sAmxSvcComp_FreeModeData(struct AmxModeData **modeData) __asm__("FUN_0806d810");
int sAmxSvcComp_FreeModeNameList(struct AmxSvcComp *comp, struct AmxModeName **list) __asm__("FUN_0806d864");
int sAmxSvcComp_GetMultiMode(struct AmxSvcComp *comp, const char *name, struct AmxMultiMode **mode)
    __asm__("FUN_0806d8f4");
int sAmxSvcComp_FreeMultiModeList(struct AmxSvcComp *comp) __asm__("FUN_0806dd0c");
int sAmxSvcComp_GetModeData(struct AmxSvcComp *comp, const char *name, struct AmxModeData **data)
    __asm__("FUN_0806ddc8");
int sAmxSvcComp_SendResponse(struct AmxSvcComp *comp, struct GCFStruct *msg, int error) __asm__("FUN_0806de60");
int sAmxSvcComp_SetMode(struct AmxSvcComp *comp, const char *name, unsigned int option) __asm__("FUN_0806d9b8");
int sAmxSvcComp_CbSetModeLayer(void *data, void *message) __asm__("FUN_0806df34");
int sAmxSvcComp_CbSetMode(void *data, void *message) __asm__("FUN_0806e0d0");
int sAmxSvcComp_CbGetNodes(void *data, void *message) __asm__("FUN_0806e2c4");
int sAmxSvcComp_CbSetMonitoring(void *data, void *message) __asm__("FUN_0806e550");
int sAmxSvcComp_CbGetVersion(void *data, void *message) __asm__("FUN_0806e65c");
int AudioMatrix_GetMatrixModeState(void *matrix, const char *name, unsigned int *option) __asm__("FUN_080f6d4c");
int AudioMatrix_CheckMatrixModeOverlap(void *matrix, const char *name) __asm__("FUN_080f6eac");
int AudioMatrix_SetMatrixMode(void *matrix, const char *name, unsigned int option) __asm__("FUN_080f6fbc");
int AudioMatrix_SetTrace(void *matrix, struct GCFListFV *channels, int period, AmxTraceFn trace) __asm__("FUN_080f77ac");
int AudioMatrix_AddInputChannel(void *matrix, const char *name, void **channel) __asm__("FUN_080f63f8");
int AudioMatrix_RemoveInputChannel(void *matrix, void *channel) __asm__("FUN_080f656c");
int AudioMatrix_AddOutputChannel(void *matrix, const char *name, int depth, void **channel) __asm__("FUN_080f66d8");
int AudioMatrix_RemoveOutputChannel(void *matrix, void *channel) __asm__("FUN_080f6898");
int AudioMatrix_AddExOutputChannel(void *matrix, const char *name, void *received, void *arg, void **channel)
    __asm__("FUN_080f69f0");
int AudioMatrix_StopMatrix(void *matrix) __asm__("FUN_080f6cd8");
int AudioMatrix_DeInit(void **matrix) __asm__("FUN_080f7938");

#endif
