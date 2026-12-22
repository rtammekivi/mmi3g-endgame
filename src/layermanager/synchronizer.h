#ifndef SYNCHRONIZER_H
#define SYNCHRONIZER_H

#include "intmap.h"

enum {
    SYNC_IDLE = 0,
    SYNC_PENDING = 1,
    SYNC_REQUESTED = 2,
    SYNC_UPDATING = 3,
    SYNC_DONE = 4
};

extern IntMap *syncStates __asm__("d_08054484");
extern IntMap *syncReceiveIds __asm__("d_08054488");

void syncInit(void) __asm__("FUN_080502c8");
void syncDestroy(void) __asm__("FUN_08050300");
void syncAdd(int cid) __asm__("FUN_0805032c");
void syncRemove(int cid) __asm__("FUN_08050368");
void syncReply(void) __asm__("FUN_080503a0");
void syncMarkDone(void) __asm__("FUN_08050408");
void syncMarkUpdating(void) __asm__("FUN_08050448");
void syncSetPending(int cid, int rcvid) __asm__("FUN_08050488");
void syncRequest(int cid) __asm__("FUN_080504c4");
int syncGetState(int cid) __asm__("FUN_0805050c");

#endif
