#include "scp.h"

void *sMQueue_Create(const char *name) __asm__("FUN_000390f4");
int starRec_PAL_PosixQueuesInitImplementation(void);

int IPC_Com_Init_MQUEUE_QNX(void **out, const char *name)
{
    int ret = 0;
    void *queue;

    if (out == NULL) {
        ret = 4;
    } else {
        queue = sMQueue_Create(name);
        if (queue == NULL) {
            ret = 6;
        } else if (starRec_PAL_PosixQueuesInitImplementation() != 0) {
            internStarRec_PAL_free(queue);
            ret = 7;
            *out = NULL;
        } else {
            *out = queue;
        }
    }
    return ret;
}
