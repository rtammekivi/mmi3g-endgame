#ifndef SCP_H
#define SCP_H

#include <stddef.h>
#include "pal.h"

int StarRec_PAL_strcmp(const char *a, const char *b);

void *MemMgr_Init(int size, int count);
void MemMgr_Shutdown(void *mem);
void *MemMgr_Malloc(void *mem, unsigned int size, void **ref);
void *MemMgr_Calloc(void *mem, unsigned int size, void **ref);
void MemMgr_Free__(void *mem, void *ptr);
int MemMgr_SetGC(void *mem, int dec);
int MemMgr_GetGC(void *mem);
int MemMgr_GC(void *mem);

typedef struct MsgQueue MsgQueue;

int MsgQueue_Init(MsgQueue **queue, unsigned int size);
int MsgQueue_DeInit(MsgQueue **queue);

int GCFParse_Init(void *parser);
int GCFParse_DeInit(void *parser);

typedef struct GCFRouterNode {
    int a;
    int b;
    void *channel;
    struct GCFRouterNode *next;
} GCFRouterNode;

typedef struct GCFRouterData {
    void *parser;
    StarRec_PAL_Thread thread;
    StarRec_PAL_Mutex listMutex;
    StarRec_PAL_Mutex lockMutex;
    StarRec_PAL_Sema sema;
    int readers;
    void *mem;
    char *name;
    char *errMsg;
    GCFRouterNode *channels;
    GCFRouterNode *defChannel;
    void *table;
    MsgQueue *queue;
    unsigned int modeIn;
    unsigned int modeOut;
    void *monitorCb;
    void *monitorArg;
} GCFRouterData;

typedef struct GCFRouterIf {
    void *fn[6];
    GCFRouterData *data;
} GCFRouterIf;

#endif
