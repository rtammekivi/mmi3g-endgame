#ifndef CDCHANNEL_H
#define CDCHANNEL_H

#include "scp.h"

typedef struct CDRouterIf CDRouterIf;

struct CDRouterIf {
    int (*requestBuf)(CDRouterIf *r, int size, void **buf);
    int (*releaseBuf)(CDRouterIf *r, void *buf);
    int (*route)(CDRouterIf *r, void *chan, void *buf, int size);
    int (*fn3)(void);
    int (*sendError)(CDRouterIf *r, void *chan, int id, const char *text);
    int (*sendInfo)(CDRouterIf *r, void *chan, int id, void *msg);
};

typedef struct CDRouterId {
    int a;
    int id;
} CDRouterId;

typedef struct CDRouter {
    CDRouterIf *rif;
    void *parser;
    int a8;
    MsgQueue *queue;
    StarRec_PAL_Thread thread;
    int a14;
    CDRouterId *ident;
    int state;
} CDRouter;

typedef struct CDChannel {
    int a0[4];
    CDRouter *d;
} CDChannel;

int CDChannel_SendError2Router(CDChannel *chan, const char *text);

#endif
