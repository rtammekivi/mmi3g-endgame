#ifndef RESMGR_H
#define RESMGR_H

#include <sys/iofunc.h>
#include <sys/dispatch.h>

#include "../ShowDisplayables/GLayermanagerResourcemanager.h"
#include "intmap.h"

#define DCMD_LMGR_DEBUG_UPDATE_VFB __DIOT(_DCMD_MISC, 15, int)
#define DCMD_LMGR_SET_CHROMA __DIOT(_DCMD_MISC, 16, tChroma)
#define DCMD_LMGR_SET_REFRESH_RATE __DIOTF(_DCMD_MISC, 17, tRefreshRate)

typedef struct {
    int cid;
    unsigned int mode;
    unsigned int color0;
    unsigned int color1;
} tChroma;

typedef struct {
    unsigned int displayNumber;
    int refresh;
    int success;
} tRefreshRate;

extern IntMap *pendingReplies __asm__("d_08058678");
extern int debugOutput __asm__("d_080543d8");
extern char statusText[16384] __asm__("d_08054678");

void replyPending(int cid) __asm__("FUN_08042528");
void terminate(int status) __asm__("FUN_08042590");
void signalHandler(int signal) __asm__("FUN_080425ac");
int dataReadHandler(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_080425dc");
char *nextToken(char *text, char **rest) __asm__("FUN_08042694");
int dataWriteHandler(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_08042714");
int unblockHandler(resmgr_context_t *ctp, io_pulse_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_080428d0");
int devCtlHandler(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_08042940");

#endif
