/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CLwtJobBase.h"

void *reserveQueue(CNavDataQueue *queue, int size) __asm__("FUN_081fb790");
void initResultHeader(SLwtResult *result, int type, unsigned short job, unsigned short handle) __asm__("FUN_08f07178");
void *getResultMessage(CLwtJobBase *job, const SLwtRequest &request, int size, int type) __asm__("FUN_08f0da6c");

void *getResultMessage(CLwtJobBase *, const SLwtRequest &request, int size, int type)
{
    SLwtResult *result = (SLwtResult *)reserveQueue(request.m_queue, size);
    if (result)
        initResultHeader(result, type, request.m_job, request.m_handle);
    return result;
}
