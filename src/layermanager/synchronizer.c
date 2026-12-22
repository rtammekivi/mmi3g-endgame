#include "synchronizer.h"
#include <errno.h>
#include <sys/neutrino.h>

void syncInit(void)
{
    syncReceiveIds = intMapCreate(256);
    syncStates = intMapCreate(256);
}

void syncDestroy(void)
{
    intMapDestroy(syncReceiveIds);
    intMapDestroy(syncStates);
}

void syncAdd(int cid)
{
    intMapSet(syncReceiveIds, cid, 0);
    intMapSet(syncStates, cid, SYNC_IDLE);
}

void syncRemove(int cid)
{
    intMapRemove(syncReceiveIds, cid);
    intMapRemove(syncStates, cid);
}

void syncReply(void)
{
    int i = 0;

    for (i = 0; i <= syncStates->last; i++)
    {
        if (syncStates->values[i] == SYNC_DONE)
        {
            MsgReply(syncReceiveIds->values[i], EOK, NULL, 0);
            syncStates->values[i] = SYNC_IDLE;
        }
    }
}

void syncMarkDone(void)
{
    int i = 0;

    for (i = 0; i <= syncStates->last; i++)
    {
        if (syncStates->values[i] == SYNC_UPDATING)
            syncStates->values[i] = SYNC_DONE;
    }
}

void syncMarkUpdating(void)
{
    int i = 0;

    for (i = 0; i <= syncStates->last; i++)
    {
        if (syncStates->values[i] == SYNC_REQUESTED)
            syncStates->values[i] = SYNC_UPDATING;
    }
}

void syncSetPending(int cid, int rcvid)
{
    intMapSet(syncReceiveIds, cid, rcvid);
    intMapSet(syncStates, cid, SYNC_PENDING);
}

void syncRequest(int cid)
{
    if (intMapGet(syncStates, cid) == SYNC_PENDING)
        intMapSet(syncStates, cid, SYNC_REQUESTED);
}

int syncGetState(int cid)
{
    return intMapGet(syncStates, cid);
}
