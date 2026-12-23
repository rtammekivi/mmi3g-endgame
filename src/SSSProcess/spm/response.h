#include "callback.h"

union GCFValue {
    struct GCFFV *list;
    const char *str;
    int number;
};

struct GCFFV {
    struct GCFFV *next;
    int f4[3];
    int type;
    union GCFValue value;
};

struct GCFMessage {
    struct GCFStruct gcf;
    int f20;
    struct GCFFV *values;
};

int GCFStruct_InitFV(struct GCFFV **fv, const char *name);
int GCFStruct_InitListFV(struct GCFFV **fv, const char *name);
int GCFStruct_FreeFV(struct GCFFV *fv);
int GCFStruct_SetFV_Value(struct GCFFV *fv, int type, const char *value);
int GCFStruct_AppendFV(struct GCFStruct *gcf, struct GCFFV *fv);
int GCFStruct_AppendListFV(struct GCFFV *list, struct GCFFV *fv);
int GCFStruct_GetNextFV4Name(struct GCFFV *fv, const char *name, struct GCFFV **value);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int GCFCreator_Create(struct GCFStruct *gcf, void **msg);
